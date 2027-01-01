from __future__ import annotations

import re

from .common import HOOKS_DIR, MOD_PARTS_DIR, read_file, read_patch
from .cpp_patcher import CppPatcher
from .url_processor import URLProcessor


class StartButtonPosition(URLProcessor):
    def __init__(self):
        url = "https://raw.githubusercontent.com/ramensoftware/windhawk-mods/refs/heads/main/mods/taskbar-start-button-position.wh.cpp"
        super().__init__(url, "StartButtonPosition", "b")

    def format_content(self, content: str) -> str:
        patch = CppPatcher(content, source_name=self.name)

        self._remove_unused_upstream_code(patch)
        self._rename_and_disable_upstream_hooks(patch)
        self._share_the_module_load_hook(patch)
        self._leave_out_unused_upstream_hooks(patch)
        self._patch_start_menu_logic(patch)
        self._insert_custom_hooks(patch)
        self._patch_dwm_targeting(patch)
        self._patch_reload_and_settings(patch)
        self._guard_taskbar_xaml_root_lookup(patch)

        return (
            patch.prepend(
                "bool ApplyStyle(FrameworkElement const& element, std::wstring monitorName);\n"
                "bool InitializeDebounce();\n"
                "DispatcherTimer debounceTimer{nullptr};\n\n"
            )
            # Since v1.3.4, upstream also waits here while unloading, for the
            # calls its arrange hook queued on the taskbar's thread. That hook
            # is disabled in _patch_start_menu_logic, so there are none.
            .replace_function(
                "void ApplySettingsStartButtonPosition(HWND hTaskbarWnd)",
                read_patch("startbuttonposition_apply_settings_window_guard.cpp"),
                label="apply settings only to a taskbar window that exists",
            )
            .replace_regex(
                re.escape(
                    """    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }"""
                ),
                """    bool loadedTaskbarDllForHooking = false;
    HMODULE module = GetModuleHandle(L"taskbar.dll");
    if (!module) {
        module = LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        loadedTaskbarDllForHooking = module != nullptr;
    }
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }""",
                in_function="bool HookTaskbarDllSymbolsStartButtonPosition()",
            )
            .replace_regex(
                re.escape("""return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));"""),
                """ if (!HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed");
        if (loadedTaskbarDllForHooking) {
            FreeLibrary(module);
        }
        return false;
    }
    return true;""",
                in_function="bool HookTaskbarDllSymbolsStartButtonPosition()",
            )
            .insert_before_literal(
                r"using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);",
                read_patch("startbuttonposition_notification_center_hack.cpp"),
            )
            # Fork addition: the Start button menu hook (win-dock-mod.cpp) rides
            # on this module's Taskbar.View.dll load handling.
            .insert_before_literal(
                "return HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks));",
                "HookStartButtonContextMenuPositionTai(module);\n    ",
                in_function="bool HookTaskbarViewDllSymbolsStartButtonPosition(HMODULE module)",
            )
            # Fork addition: see HookSymbolsTai in top-level-definitions.cpp.
            .replace_regex(
                r"(?<![\w:])HookSymbols\(module,",
                "HookSymbolsTai(module,",
                label="share symbol cache entries between HookSymbols calls",
            )
            .text()
        )

    def _share_the_module_load_hook(self, patch: CppPatcher) -> None:
        # Fork addition: the taskbar icon size module's LoadLibraryExW_Hook
        # passes Taskbar.View.dll on (see HandleLoadedModuleIfTaskbarView and
        # RunModuleHooksTai in top-level-definitions.cpp). This module's own
        # hook of LoadLibraryExW was always refused, as the second hook of the
        # same function by one mod.
        patch.replace_literal(
            """        if (HookTaskbarViewDllSymbolsStartButtonPosition(module)) {
            Wh_ApplyHookOperations();
        }""",
            "        RunModuleHooksTai([module] { return HookTaskbarViewDllSymbolsStartButtonPosition(module); });",
            count=1,
            in_function="void HandleLoadedModuleIfTaskbarView(HMODULE module, LPCWSTR lpLibFileName)",
            label="hook Taskbar.View.dll on a worker",
        )
        patch.replace_regex(
            r'\s*HMODULE kernelBaseModule = GetModuleHandle\(L"kernelbase\.dll"\);'
            r"\s*auto pKernelBaseLoadLibraryExW =\s*\(decltype\(&LoadLibraryExW\)\)"
            r'GetProcAddress\(kernelBaseModule,\s*"LoadLibraryExW"\);'
            r"\s*WindhawkUtils::SetFunctionHook\(pKernelBaseLoadLibraryExW,"
            r"\s*LoadLibraryExW_Hook_StartButtonPosition,\s*&LoadLibraryExW_Original\);",
            "\n        // Fork addition: the taskbar icon size module's LoadLibraryExW_Hook"
            "\n        // passes the module on (see HandleLoadedModuleIfTaskbarView).",
            count=1,
            in_function="BOOL Wh_ModInitStartButtonPosition()",
            label="drop the refused LoadLibraryExW hook",
        )
        patch.remove_function(
            "HMODULE WINAPI LoadLibraryExW_Hook_StartButtonPosition(",
            label="remove the unused LoadLibraryExW hook",
        )
        patch.remove_literal(
            "using LoadLibraryExW_t = decltype(&LoadLibraryExW);",
            count=1,
            label="remove the unused LoadLibraryExW type",
        )

    def _leave_out_unused_upstream_hooks(self, patch: CppPatcher) -> None:
        # Fork addition. Since v1.3.3, upstream hooks TaskbarFrame::ChildItemBounds
        # so that the buttons it pins are reported where they were arranged,
        # and twinui.pcshell.dll so that the search window stays by a search
        # button pinned to the left. This mod pins no buttons (the arrange hook
        # and ApplyStyle(XamlRoot) are disabled below) and has no setting for
        # pinning search, and the twinui.pcshell.dll lookup would run in
        # Wh_ModInit, holding up Explorer's start while its symbols download
        # after a Windows update.
        patch.remove_regex(
            r'\s*\{\s*\{LR"\([^"]*::ChildItemBounds\(void\)const \)"\},'
            r"\s*&TaskbarFrame_ChildItemBounds_Original,"
            r"\s*TaskbarFrame_ChildItemBounds_Hook,\s*true,\s*\},",
            count=1,
            in_function="bool HookTaskbarViewDllSymbolsStartButtonPosition(HMODULE module)",
            label="leave TaskbarFrame::ChildItemBounds unhooked",
        )
        patch.remove_regex(
            r"\s*if \(!HookTwinuiPcshellSymbols\(\)\) \{.*?\}",
            count=1,
            in_function="BOOL Wh_ModInitStartButtonPosition()",
            label="leave twinui.pcshell.dll unhooked in Wh_ModInit",
        )

    def _remove_unused_upstream_code(self, patch: CppPatcher) -> None:
        patch.remove_function("FrameworkElement EnumChildElements(")
        patch.remove_function("FrameworkElement FindChildByName(")
        patch.remove_function("FrameworkElement FindChildByClassName(")
        patch.remove_function("HWND FindCurrentProcessTaskbarWnd(")
        patch.remove_function("HMODULE GetTaskbarViewModuleHandle(")
        patch.remove_literal("LoadLibraryExW_t LoadLibraryExW_Original;")
        patch.remove_regex(
            r"ExperienceToggleButton_UpdateButtonPadding_t[\s\w\d]*?ExperienceToggleButton_UpdateButtonPadding_Original;",
            label="remove ExperienceToggleButton original pointer",
        )
        patch.remove_function("void WINAPI ExperienceToggleButton_UpdateButtonPadding_Hook(")
        # ramensoftware removed AugmentedEntryPointButton_UpdateButtonPadding
        # from taskbar-start-button-position.wh.cpp; only class-name string
        # comparisons remain. Kept as optional so the build still succeeds now
        # and still strips the symbol if upstream ever reintroduces it.
        patch.remove_regex(
            r"AugmentedEntryPointButton_UpdateButtonPadding_t[\s\w\d]*?AugmentedEntryPointButton_UpdateButtonPadding_Original;",
            label="remove AugmentedEntryPointButton original pointer",
            required=False,
        )
        patch.remove_literal("std::atomic<bool> g_unloading;")
        # NOTE: upstream used to strip `void ApplyStyle();` here, presumably to
        # clear a global forward declaration that clashed with the injected
        # `bool ApplyStyle(FrameworkElement const&, std::wstring)`. In current
        # ramensoftware sources the only occurrence lives inside
        # `namespace StartMenuUI`, where it neither clashes (different scope and
        # signature) nor is optional: StartMenuUI calls ApplyStyle() from a
        # property-changed lambda before the definition, so removing the
        # declaration breaks that call. Left in place deliberately.
        # ramensoftware no longer declares the MONITOR_DPI_TYPE typedef in this
        # mod (it comes from the taskbar-icon-size module, which is concatenated
        # first). remove_typedef_enum() has no `required` escape, so inline the
        # equivalent removal as optional.
        patch.remove_regex(
            r"typedef\s+enum\s+MONITOR_DPI_TYPE\s*\{.*?\}\s*MONITOR_DPI_TYPE\s*;",
            label="remove typedef enum: MONITOR_DPI_TYPE",
            required=False,
        )

    def _rename_and_disable_upstream_hooks(self, patch: CppPatcher) -> None:
        patch.replace_literal(
            "BOOL Wh_ModSettingsChangedStartButtonPosition(BOOL* bReload)",
            "BOOL Wh_ModSettingsChangedStartButtonPosition()",
            count=1,
        )
        # Optional for the same reason as the removal above.
        patch.replace_literal(
            "AugmentedEntryPointButton_UpdateButtonPadding_Hook",
            f"AugmentedEntryPointButton_UpdateButtonPadding_Hook_{self.name}",
            required=False,
        )
        patch.replace_literal("HookTaskbarViewDllSymbols", f"HookTaskbarViewDllSymbols{self.name}")
        patch.replace_literal("LoadLibraryExW_Hook", f"LoadLibraryExW_Hook_{self.name}")
        patch.replace_literal(
            "} g_settings_startbuttonposition;",
            "    bool MoveFlyoutNotificationCenter=true;\n} g_settings_startbuttonposition;",
            count=1,
            label="add MoveFlyoutNotificationCenter setting",
        )
        patch.replace_literal("UIElement_Arrange_Hook", f"IUIElement_Arrange_Hook_{self.name}")

    def _patch_start_menu_logic(self, patch: CppPatcher) -> None:
        patch.replace_literal(
            "std::wstring processFileName = GetProcessFileName(processId);",
            "TCHAR className[256];\n"
            "    GetClassName(hwnd, className, 256);\n"
            "    std::wstring windowClassName(className);\n"
            "    std::wstring processFileName = GetProcessFileName(processId);\n"
            '    Wh_Log(L"process: %s, windowClassName: %s",processFileName.c_str(),windowClassName.c_str());',
            count=1,
            label="log process and window class",
        )

        patch.disable_function_at_start(
            "bool ApplyStyle(XamlRoot xamlRoot)",
            "if(true)return false;",
            label="disable upstream ApplyStyle(XamlRoot)",
        )

        # The replacement handler below takes the monitor; upstream's handlers
        # take whether the taskbar is vertical (v1.3.3).
        patch.replace_literal(
            "ApplyStyleRedesignedStartMenu(content, verticalTaskbar);",
            "ApplyStyleClassicStartMenu(content, monitor);",
            count=1,
            label="route redesigned start menu to classic position handler",
        )
        patch.replace_literal(
            "ApplyStyleClassicStartMenu(content, verticalTaskbar);",
            "ApplyStyleClassicStartMenu(content, monitor);",
            count=1,
            label="pass the monitor to the classic position handler",
        )

        patch.replace_literal(
            "auto original = [=] { return IUIElement_Arrange_Original(pThis, rect); };",
            "auto original = [=] { return IUIElement_Arrange_Original(pThis, rect); };\nif(true)return original();",
            count=1,
            label="disable upstream arrange hook body",
        )

        # Fork addition. Since v1.3.4, upstream opens the Start button's
        # right-click menu at the left edge of the screen whatever its settings
        # say, because it always keeps the Start button there. Here the button
        # is in the island, and the menu is moved to it only with
        # MoveFlyoutStartMenu on (see MoveStartButtonContextMenuAnchorTai). With
        # that off, the menu stays where Windows opens it.
        patch.replace_literal(
            "!g_unloading && g_inShowStartButtonContextMenu)",
            "!g_unloading && g_settings_startbuttonposition.startMenuOnTheLeft &&\n"
            "        g_inShowStartButtonContextMenu)",
            count=1,
            in_function="HRESULT WINAPI TaskbarFrame_get_Alignment_Hook(void* pThis, int* alignment)",
            label="keep the Start button's menu tied to MoveFlyoutStartMenu",
        )

        patch.replace_function(
            "void ApplyStyleClassicStartMenu(FrameworkElement content, bool verticalTaskbar)",
            read_patch("startbuttonposition_apply_style_classic_start_menu.cpp"),
            label="replace ApplyStyleClassicStartMenu",
        )

        patch.replace_literal(
            "g_horizontalAlignmentOverride.Set(frameRoot, HorizontalAlignment::Left);",
            "g_horizontalAlignmentOverride.Set(frameRoot, HorizontalAlignment::Center);",
            count=1,
            label="center classic start menu frame root",
        )

    def _insert_custom_hooks(self, patch: CppPatcher) -> None:
        patch.insert_after_literal(
            "WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {",
            read_file(HOOKS_DIR / "taskbar.dll_sigs.cpp"),
            label="insert taskbar.dll signatures",
        )
        patch.insert_after_literal(
            "WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {",
            read_file(HOOKS_DIR / "Taskbar.View.dll_sigs.cpp"),
            label="insert Taskbar.View.dll signatures",
        )
        patch.insert_before_literal(
            "bool HookTaskbarDllSymbolsStartButtonPosition() {",
            read_file(HOOKS_DIR / "taskbar.dll_methods.cpp") + "\n",
            label="insert taskbar.dll hook methods",
        )
        patch.insert_before_literal(
            "bool HookTaskbarViewDllSymbolsStartButtonPosition(HMODULE module) {",
            read_file(HOOKS_DIR / "Taskbar.View.dll_methods.cpp") + "\n",
            label="insert Taskbar.View.dll hook methods",
        )

    def _patch_dwm_targeting(self, patch: CppPatcher) -> None:
        # Fork addition. ramensoftware v1.3.1 dropped this early return: its
        # hook now handles Search alone and uses the hide to move Search back
        # where Windows had it. The placement below replaces that logic and
        # never needs the hide, where it only moved each window to the spot it
        # already had, and overwrote the saved original X and width with the
        # moved ones. Each of those moves also blocked the Explorer thread
        # hiding Start, as when an app is launched from it (see
        # MoveFlyoutWindowTai).
        patch.insert_after_literal(
            'Wh_Log(L"> %08X %s", (DWORD)(DWORD_PTR)hwnd, cloak ? L"cloak" : L"uncloak");',
            "\n    if (cloak) {\n        return original();\n    }",
            in_function="HRESULT WINAPI DwmSetWindowAttribute_Hook(",
            label="leave hiding flyouts alone",
        )
        resolve_monitor = (
            "HMONITOR monitor = ResolveFlyoutMonitorTai(\n"
            "        hwnd, target == DwmTarget::StartMenu    ? FlyoutKindTai::StartMenu\n"
            "              : target == DwmTarget::SearchHost ? FlyoutKindTai::Search\n"
            "                                                : FlyoutKindTai::NotificationCenter);"
        )
        patch.replace_literal(
            "HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);",
            resolve_monitor,
            count=1,
            label="resolve flyout monitor from taskbar invocation",
        )
        # ramensoftware removed the `UINT monitorDpiX = 96; ... GetDpiForMonitor(...)`
        # block this patch used to replace, but the injected placement code still
        # reads monitorDpiX/monitorDpiY -- without this the generated file does not
        # compile ("undeclared identifier"). So declare them ourselves, right where
        # upstream used to, keeping the original 96-DPI fallback semantics.
        # MONITOR_DPI_TYPE / MDT_DEFAULT / GetDpiForMonitor all come from the
        # taskbar-icon-size module, which is concatenated ahead of this one.
        patch.insert_after_literal(
            resolve_monitor,
            """
    UINT monitorDpiX = 96;
    UINT monitorDpiY = 96;
    if (!monitor ||
        FAILED(GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX,
                                &monitorDpiY)) ||
        monitorDpiX == 0 || monitorDpiY == 0) {
        monitorDpiX = 96;
        monitorDpiY = 96;
    }""",
            label="declare and validate target monitor dpi",
        )
        patch.insert_after_literal(
            "enum class DwmTarget {",
            "\n        ShellExperienceHost,",
            label="add ShellExperienceHost DwmTarget",
        )
        patch.replace_regex(
            r"target = DwmTarget::SearchHost;\s+}",
            """target = DwmTarget::SearchHost;
    }else if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") == 0) {
        target = DwmTarget::ShellExperienceHost;
    } """,
            count=1,
            label="target ShellExperienceHost",
        )
        patch.replace_literal(
            "GetMonitorInfo(monitor, &monitorInfo);",
            read_patch("startbuttonposition_monitor_taskbar_state_lookup.cpp"),
            count=1,
            label="load taskbar state for monitor",
        )
        patch.replace_literal(
            """    if (_wcsicmp(processFileName.c_str(), L"SearchHost.exe") == 0) {
        target = DwmTarget::SearchHost;
    }else if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") == 0) {
        target = DwmTarget::ShellExperienceHost;
    }  else {
        return original();
    }""",
            """    if (_wcsicmp(processFileName.c_str(), L"StartMenuExperienceHost.exe") == 0) {
        target = DwmTarget::StartMenu;
    } else if (_wcsicmp(processFileName.c_str(), L"SearchHost.exe") == 0) {
        target = DwmTarget::SearchHost;
    }else if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") == 0) {
        if (_wcsicmp(windowClassName.c_str(), L"Windows.UI.Core.CoreWindow") != 0 ||
            !IsNotificationCenterShellExperienceHostWindowTai(hwnd)) {
            return original();
        }
        target = DwmTarget::ShellExperienceHost;
    }  else {
        return original();
    }
    """,
            count=1,
            label="add StartMenuExperienceHost target branch",
        )
        patch.insert_after_literal(
            "enum class DwmTarget {",
            "\n        StartMenu,",
            label="add StartMenu DwmTarget",
        )
        patch.replace_literal("HWND g_searchMenuWnd;", "HWND g_searchMenuWnd, g_startMenuWnd;", count=1)
        patch.replace_literal(
            "int g_searchMenuOriginalPos;",
            "int g_searchMenuOriginalPos, g_startMenuOriginalWidth;",
            count=1,
        )
        # From upstream's placement of Search to the end of the hook. Since
        # v1.3.4 upstream ends with two moves, one before a window is shown and
        # one after it is hidden. Only the first is needed here, as hiding
        # returned early above. For how the window is moved, see
        # MoveFlyoutWindowTai.
        patch.replace_regex(
            r"if \(target == DwmTarget::SearchHost\) \{.*return hr;",
            read_patch("startbuttonposition_start_menu_position_code.cpp")
            + "\nMoveFlyoutWindowTai(hwnd, x, y, cx, cy);\n    return original();",
            count=1,
            in_function="HRESULT WINAPI DwmSetWindowAttribute_Hook(",
            label="replace the placement and the move",
        )
        # Up to v1.3.2 this also removed the collapse of the pinned buttons
        # (margin.Right = -width and its undo), which sat in ApplyStyle(XamlRoot)
        # and so never ran. v1.3.3 moved it to ApplyClusterButtonCollapse,
        # which only ApplyStyle(XamlRoot) and the arrange hook call, both
        # disabled in _patch_start_menu_logic.

    def _guard_taskbar_xaml_root_lookup(self, patch: CppPatcher) -> None:
        # Fork addition. Upstream reads a taskbar's XAML root through Explorer's
        # objects without checking that they exist yet. It only does so when its
        # settings change, but this mod does it on nearly every taskbar message,
        # including during a display change, when a secondary taskbar can have a
        # TaskbarHost but no frame yet (TaskbarHost::FrameHeight checks for
        # that too). Reading through the missing frame crashed Explorer
        # (0xC0000005, TrayUI::_StuckTrayChange on the stack), which in turn
        # restarts every taskbar.
        signature = "XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2])"
        patch.insert_before_literal(
            "auto* taskbarElementIUnknown =",
            "if (!taskbarHostSharedPtr[0]) {\n"
            "        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);\n"
            "        return nullptr;\n"
            "    }\n    ",
            in_function=signature,
            label="guard a TaskbarHost pointer that is null",
        )
        patch.insert_before_literal(
            "FrameworkElement taskbarElement = nullptr;",
            "if (!taskbarElementIUnknown) {\n"
            "        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);\n"
            "        return nullptr;\n"
            "    }\n    ",
            in_function=signature,
            label="guard a TaskbarHost without a frame",
        )
        patch.replace_literal(
            "auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;",
            "XamlRoot result = nullptr;\n"
            "    try {\n"
            "        result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;\n"
            "    } catch (...) {\n"
            "    }",
            count=1,
            in_function=signature,
            label="catch a frame whose XAML is being torn down",
        )
        for lookup in (
            "XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd)",
            "XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd)",
        ):
            patch.insert_after_literal(
                "void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);",
                "\n    if (!taskBand) {\n        return nullptr;\n    }",
                in_function=lookup,
                label="guard a task band window without its object",
            )

    def _patch_reload_and_settings(self, patch: CppPatcher) -> None:
        patch.disable_function_at_start(
            "void Wh_ModUninitStartButtonPosition()",
            "if(true)return;",
            label="disable Wh_ModUninitStartButtonPosition",
        )
        patch.replace_regex(
            r"if \(!ApplyStyle\(xamlRoot\)\) \{.*?\}",
            read_patch("startbuttonposition_apply_style_reload_block.cpp"),
            count=1,
            label="replace ApplyStyle reload block",
        )
        patch.replace_literal(
            'Wh_GetIntSetting(L"startMenuOnTheLeft");',
            'Wh_GetIntSetting(L"Flyouts.MoveFlyoutStartMenu");\n'
            'g_settings_startbuttonposition.MoveFlyoutNotificationCenter = '
            '!IsSettingOptionTai(L"Flyouts.NotificationCenter", L"windows");',
            count=1,
            label="load custom flyout settings",
        )
