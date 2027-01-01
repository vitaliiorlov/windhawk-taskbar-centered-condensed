// ==WindhawkMod==
// @id              taskbar-dock-like-vo
// @name            TAI (taskbar as island) for Windows 11 - vo fork
// @description     Centers and floats the taskbar as an animated dock. Fork changes are linked under Details.
// @version         1.5.295-vo
// @author          vitaliiorlov (fork of DarkionAvey)
// @github          https://github.com/vitaliiorlov/windhawk-taskbar-centered-condensed
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         ShellHost.exe
// @include         ShellExperienceHost.exe
// @compilerOptions -ldwmapi -lole32 -loleaut32 -lruntimeobject -lshcore -lcomctl32 -lgdi32 -lversion
// @architecture    x86-64
// ==/WindhawkMod==
// This mod is based on code released under the GNU General Public License v3.0.
// Fork of https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed
// For bug reports and feedback about this fork:
// https://github.com/vitaliiorlov/windhawk-taskbar-centered-condensed
// ==WindhawkModReadme==
/*
![Screenshot](https://raw.githubusercontent.com/vitaliiorlov/windhawk-taskbar-centered-condensed/main/screenshot.png)
# TAI (Taskbar as (an) island) for Windows 11
TAI lets you transform your Windows 11 taskbar into a smooth floating dock without losing any of the original taskbar functionality!
# Bug reports
This is a fork. File issues with **this fork** here: https://github.com/vitaliiorlov/windhawk-taskbar-centered-condensed/issues
For problems that also reproduce on upstream TAI, please report them upstream
instead: https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed/issues
---
> ## 🍴 This is a personal fork
>
> Upstream: [DarkionAvey/windhawk-taskbar-centered-condensed](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed).
> This fork ([vitaliiorlov/windhawk-taskbar-centered-condensed](https://github.com/vitaliiorlov/windhawk-taskbar-centered-condensed))
> tracks upstream closely; everything it adds or fixes on top is listed in
> [What's different from upstream](https://github.com/vitaliiorlov/windhawk-taskbar-centered-condensed/blob/main/FORK-CHANGES.md).
>
> ### ⚠️ Own mod ID since 1.5.271
>
> This fork used to share the mod ID `taskbar-dock-like` with the original
> TAI. It now has its own, `taskbar-dock-like-vo`, so Windhawk keeps the two
> apart. **If TAI is already installed** (the original or an earlier build of
> this fork), update it the usual way: open it in Windhawk, click **Edit**,
> paste the new code over it and compile. Windhawk moves it to the new ID.
> Don't install it with **Create a new mod** while the old one is there: you
> would get two copies, and this one stays off until the old one is removed
> or disabled. See *How to Install* below.
>
> ### New setting names since 1.5.295
>
> The settings are in groups now, which gave them new names. After an update
> from an earlier build, or from the original TAI, they start at their
> defaults. Your old values are still stored. To bring them over, update the
> mod, then run this in PowerShell:
>
> ```powershell
> irm https://raw.githubusercontent.com/vitaliiorlov/windhawk-taskbar-centered-condensed/main/tools/convert-settings.ps1 | iex
> ```
>
> [The script](https://github.com/vitaliiorlov/windhawk-taskbar-centered-condensed/blob/main/tools/convert-settings.ps1)
> changes nothing itself: it copies your old values as text, with the new
> names. Then open the mod's **Settings** in Windhawk, switch to **Textual
> mode**, replace everything with the copied text and save.
>
> ### Building
>
> ```powershell
> python assemble-mod.py
> ```
>
> Requires `requests` and `art`. The pipeline fetches the latest
> `taskbar-icon-size` and `taskbar-start-button-position` from ramensoftware on
> every run and re-applies the patches, so a build can start failing when those
> upstream sources change. That is deliberate: `dependencies/cpp_patcher.py`
> raises rather than silently emitting a broken mod. Fork changes belong in
> `mod-parts/`, `dependencies/patches/`, or the processors — never in
> `dependencies/modified-dependencies/`, which is regenerated output.
>
> ### Symbol cache
>
> `.github/workflows/symbol-cache.yml` runs `tools/update-symbol-cache.py`
> every hour and whenever the mod changes on `main`. The script reads the
> ported symbols that windhawk-mod-symbol-cache has for the DLLs the mod
> hooks and writes the mod's symbols from them to the `symbol-cache` branch,
> in the format of Windhawk's online symbol cache, and the mod points Windhawk
> at `taskbar-dock-like-vo/` there. A symbol that a ported file doesn't have
> is left out, so Windhawk looks for it in Microsoft's symbol file, and a
> cache file is removed once Microsoft has published that file. The script
> needs Python 3.14 or later and nothing else; to run it by hand, give
> `--output` a checkout of the `symbol-cache` branch.
---
## 🚀 How to Install (Development Build)
⚠️ **Note:** Please disable any mods that affect taskbar height or taskbar icons—this mod already includes those
features.
1. [Install Windhawk](https://windhawk.net/) if you haven't already.
2. Copy the contents of [
   `assembled-mod.cpp`](https://raw.githubusercontent.com/vitaliiorlov/windhawk-taskbar-centered-condensed/main/assembled-mod.cpp)
   to your clipboard.
3. Open **WindHawk** and navigate to: `Explore` → `Create a new mod`.
   **Already have TAI** (the original or an earlier build of this fork)? Open
   it in Windhawk and click **Edit** instead: pasting over it moves it to this
   fork's mod ID. To keep your settings from a build before 1.5.295, see *New
   setting names since 1.5.295* above.
4. Press `Ctrl+A` to select all, then `Ctrl+V` to paste.
5. Click **Compile Mod** button on the top left corner.
6. Change the mod's settings to fit your preference.
If the mod doesn't start after an update (for example, when a Windows update
broke the previous version), turn it off and on again in Windhawk; if that
doesn't help at once, wait a minute and repeat. Restarting Explorer won't
help: Windhawk doesn't retry a mod that failed to load there for up to 4 hours.
The first time Explorer starts after a Windows update, Windhawk looks up
this mod's symbols for the updated Windows files. While Microsoft hasn't
published them yet, they come from this repository's symbol cache (see
*Symbol cache* above); if the mod started before they got there, turn it
off and on again later. Otherwise Windhawk downloads them
from Microsoft. After a large update that can take a few minutes (one in
October 2026 needed about 185 MB). Until it finishes, Explorer can take a
little longer to appear and the taskbar keeps Windows' own sizes; it is
restyled once the download is done. Restarting Explorer meanwhile only
starts the download over.
---
## 🛠 Source Code
The actual mod code is split into files under [
`mod-parts/`](https://github.com/vitaliiorlov/windhawk-taskbar-centered-condensed/blob/main/mod-parts/), which are later merged together using a Python script.
❗ **Do not edit `assembled-mod.cpp` manually**, as any changes will be overwritten in the next build cycle. Instead,
modify the source files in the `mod-parts` directory.
---
## 🙌 Credits
- [DarkionAvey](https://github.com/DarkionAvey): the original
  [TAI](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed),
  which this fork builds on.
- [Michael Maltsev (m417z)](https://github.com/m417z): every build bundles his
  mods [Taskbar height and icon size](https://windhawk.net/mods/taskbar-icon-size)
  and [Start button always on the left](https://windhawk.net/mods/taskbar-start-button-position).
- [Valentin Radu (valinet)](https://github.com/valinet) and the
  [TranslucentTB team](https://github.com/translucenttb/translucenttb), whom
  the original TAI credits.
---
# Options
### Size and shape
| Property | Name | Description | Accepted values |
| --- | --- | --- | --- |
| `Size.TaskbarHeight` | Height | From 44 to 200. Default is 74. | Whole number from 44 to 200 |
| `Size.TaskbarWidthPercent` | Width (%) | Share of each screen's width, or 0 to fit the buttons and the tray. Never narrower than those. Default is 0. | Whole number from 0 to 100 |
| `Size.TaskbarStyle` | Style |  | `floating` (Floating, with all corners rounded; the default), `docked` (On the screen edge, with square bottom corners), `fullWidth` (On the screen edge, with the background across the whole screen) |
| `Size.TaskbarOffsetY` | Gap below the taskbar | Only for the floating style. The same gap is kept above the taskbar. Default is 6. | Whole number, -2 or more |
| `Size.TaskbarCornerRadius` | Corner radius | 0 is square, half the height is the roundest. Default is 22. | Whole number from 0 to 100 |
| `Size.TaskbarBackgroundHorizontalPadding` | Space at both ends | Background left of the first button and right of the tray. Default is 2. | Whole number, 0 or more |
### Buttons and icons
| Property | Name | Description | Accepted values |
| --- | --- | --- | --- |
| `Buttons.TaskItemsAlignment` | Position |  | `island` (At the left end of the taskbar; the default), `center` (In the middle of the screen) |
| `Buttons.TaskbarIconSize` | Icon size | At least 8, at most the taskbar's height and the button width. Default is 42. | Whole number from 8 to 200 |
| `Buttons.TaskbarButtonSize` | Button width | From 44 to 300. Buttons are always as high as the taskbar. Default is 72. | Whole number from 44 to 300 |
| `Buttons.TaskButtonCornerRadius` | Button corner radius | How rounded the highlight behind an icon is. Default is 18. | Whole number from 0 to 100 |
### Tray
| Property | Name | Description | Accepted values |
| --- | --- | --- | --- |
| `Tray.TrayTaskGap` | Gap before the tray | Space between the buttons and the tray. Default is 10. | Whole number, 0 or more |
| `Tray.TrayIconSize` | Tray icon size | 15 or more, or 0 to keep Windows' own size. Default is 0. | Whole number, 0 or more |
| `Tray.TrayButtonSize` | Tray button width | 20 or more, or 0 to keep Windows' own width. Only for app icons, not for the clock, network, volume and battery. Default is 0. | Whole number, 0 or more |
| `Tray.IgnoreShowDesktopButton` | Leave out the "Show desktop" strip | The taskbar then ends before the thin strip at its right end. Default is off. | Boolean (true/false) |
### Background
| Property | Name | Description | Accepted values |
| --- | --- | --- | --- |
| `Background.BackgroundStyle` | Style | Left to Windows or another mod, the taskbar's corner radius and border aren't drawn either. | `blur` (Blurred glass; the default), `solid` (Solid color), `none` (Leave it to Windows or another mod) |
| `Background.TaskbarBackgroundOpacity` | Opacity (%) | 0 is invisible. Default is 100. | Whole number from 0 to 100 |
| `Background.TaskbarBackgroundFallbackColor` | Solid color | For the solid style. The blurred one uses it while energy saver is on or Windows' transparency effects are off. #RRGGBB, #AARRGGBB or {ThemeResource Name}. | Color, `{ThemeResource CardStrokeColorDefaultSolid}` by default |
| `Background.TaskbarBackgroundBlurAmount` | Blur | From 0 to 100. 0 shows the solid color instead. Default is 30. | Whole number from 0 to 100 |
| `Background.TaskbarBackgroundTint` | Tint (%) | How much of the tint color is laid over the blur. 100 shows the solid color instead. Default is 0. | Whole number from 0 to 100 |
| `Background.TaskbarBackgroundTintColor` | Tint color | #RRGGBB or {ThemeResource Name}. {ThemeResource SystemBaseHighColor} is white in dark mode and black in light mode. | Color, `{ThemeResource CardStrokeColorDefaultSolid}` by default |
| `Background.TaskbarBackgroundLuminosity` | Luminosity (%) | Evens out the brightness behind the taskbar. Higher looks more solid, lower more like glass. Default is 20. | Whole number from 0 to 100 |
| `Background.TaskbarBackgroundTintSaturation` | Saturation (%) | 0 is gray, 100 is unchanged, up to 500 is more colorful. Default is 200. | Whole number from 0 to 500 |
| `Background.TaskbarBackgroundInversion` | Inversion (%) | Inverts the colors behind the taskbar for more contrast. 0 is off, 100 shows the solid color instead. Default is 10. | Whole number from 0 to 100 |
### Border and dividers
| Property | Name | Description | Accepted values |
| --- | --- | --- | --- |
| `Lines.TaskbarBorderThickness` | Border thickness | In tenths of a pixel, so 8 is 0.8. 0 is no border; the dividers stay. Default is 8. | Whole number from 0 to 100 |
| `Lines.TaskbarBorderColorHex` | Color | For the border and the dividers, as #RRGGBB. | Color, `#ffffff` by default |
| `Lines.TaskbarBorderOpacity` | Opacity (%) | For the border and the dividers. Default is 10. | Whole number from 0 to 100 |
| `Lines.TrayAreaDivider` | Divider before the tray | Default is off. | Boolean (true/false) |
| `Lines.DividedAppNames` | Apps with a divider | Names or parts of names, separated by a semicolon. Regular expressions work, and upper or lower case doesn't matter. Example: Steam; Notepad\\+\\+; Settings | Text, empty by default |
| `Lines.AppsDividerAlignment` | Side of the app's divider |  | `left` (Left of the app), `right` (Right of the app; the default) |
| `Lines.AppsDividerThickness` | Divider thickness | In tenths of a pixel, so 8 is 0.8. Default is 8. | Whole number from 0 to 100 |
| `Lines.AppsDividerVerticalScale` | Divider height (%) | Share of the taskbar's height. Default is 40. | Whole number from 0 to 100 |
### Start, flyouts and menus
| Property | Name | Description | Accepted values |
| --- | --- | --- | --- |
| `Flyouts.MoveFlyoutStartMenu` | Start and Search open at the Start button | So does the Start button's right-click menu. Default is on. | Boolean (true/false) |
| `Flyouts.StartMenuOnActiveMonitor` | The Win key opens Start on the monitor in use | The one with the window you are working in, or under the mouse when the desktop or a taskbar has focus. Off is always the main display. Default is on. | Boolean (true/false) |
| `Flyouts.NotificationCenter` | Notification Center opens |  | `taskbar` (At the taskbar's right end; the default), `primaryOnly` (At the taskbar's right end, on the main display only), `windows` (Where Windows puts it) |
| `Flyouts.MoveFlyoutControlCenter` | Quick Settings open at the taskbar's right end | The panel with network, volume and battery. Default is on. | Boolean (true/false) |
| `Flyouts.MoveTrayContextMenus` | Tray and clock menus open at the taskbar's right end | The right-click menus of the clock, network, volume, battery and language. Default is on. | Boolean (true/false) |
| `Flyouts.MoveFlyoutKeyboardLayout` | The keyboard layout list opens above the language indicator | Above the tray on a monitor without the indicator. Default is on. | Boolean (true/false) |
| `Flyouts.AlignFlyoutInner` | Keep flyouts inside the taskbar's ends | Off centers Start and Search on the Start button, and Notification Center and Quick Settings on the taskbar's right end. Default is on. | Boolean (true/false) |
### Auto-hide
| Property | Name | Description | Accepted values |
| --- | --- | --- | --- |
| `AutoHide.AutoHideShowUnderTaskbarOnly` | Comes back only from under the taskbar | The mouse has to reach the screen edge under the taskbar. Off is anywhere along that edge. Default is on. | Boolean (true/false) |
| `AutoHide.AutoHideOnlyWhenCovered` | Hides only when a window touches the taskbar | For the mod "Taskbar auto-hide when maximized". Windows and notifications beside the taskbar no longer hide it. Default is on. | Boolean (true/false) |
### Other
| Property | Name | Description | Accepted values |
| --- | --- | --- | --- |
| `LogFlyoutPlacement` | Log flyout placement to a file | For finding placement bugs. Adds a line to windhawk_popup_log.txt in %TEMP% each time Start, Search, a flyout or a taskbar menu opens. Default is off. | Boolean (true/false) |
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- Size:
  - TaskbarHeight: 74
    $name: Height
    $description: From 44 to 200. Default is 74.
    #! $min: 44
    #! $max: 200
    #! $format: slider
  - TaskbarWidthPercent: 0
    $name: Width (%)
    $description: Share of each screen's width, or 0 to fit the buttons and the tray. Never narrower than those. Default is 0.
    #! $min: 0
    #! $max: 100
    #! $format: slider
  - TaskbarStyle: floating
    $name: Style
    $options:
    - floating: Floating, with all corners rounded
    - docked: On the screen edge, with square bottom corners
    - fullWidth: On the screen edge, with the background across the whole screen
  - TaskbarOffsetY: 6
    $name: Gap below the taskbar
    $description: Only for the floating style. The same gap is kept above the taskbar. Default is 6.
    #! $min: -2
    #! $showIf:
    #!   TaskbarStyle: floating
  - TaskbarCornerRadius: 22
    $name: Corner radius
    $description: 0 is square, half the height is the roundest. Default is 22.
    #! $min: 0
    #! $max: 100
  - TaskbarBackgroundHorizontalPadding: 2
    $name: Space at both ends
    $description: Background left of the first button and right of the tray. Default is 2.
    #! $min: 0
  $name: Size and shape
- Buttons:
  - TaskItemsAlignment: island
    $name: Position
    $options:
    - island: At the left end of the taskbar
    - center: In the middle of the screen
  - TaskbarIconSize: 42
    $name: Icon size
    $description: At least 8, at most the taskbar's height and the button width. Default is 42.
    #! $min: 8
    #! $max: 200
  - TaskbarButtonSize: 72
    $name: Button width
    $description: From 44 to 300. Buttons are always as high as the taskbar. Default is 72.
    #! $min: 44
    #! $max: 300
  - TaskButtonCornerRadius: 18
    $name: Button corner radius
    $description: How rounded the highlight behind an icon is. Default is 18.
    #! $min: 0
    #! $max: 100
  $name: Buttons and icons
- Tray:
  - TrayTaskGap: 10
    $name: Gap before the tray
    $description: Space between the buttons and the tray. Default is 10.
    #! $min: 0
  - TrayIconSize: 0
    $name: Tray icon size
    $description: 15 or more, or 0 to keep Windows' own size. Default is 0.
    #! $min: 0
  - TrayButtonSize: 0
    $name: Tray button width
    $description: 20 or more, or 0 to keep Windows' own width. Only for app icons, not for the clock, network, volume and battery. Default is 0.
    #! $min: 0
  - IgnoreShowDesktopButton: false
    $name: Leave out the "Show desktop" strip
    $description: The taskbar then ends before the thin strip at its right end. Default is off.
  $name: Tray
- Background:
  - BackgroundStyle: blur
    $name: Style
    $description: Left to Windows or another mod, the taskbar's corner radius and border aren't drawn either.
    $options:
    - blur: Blurred glass
    - solid: Solid color
    - none: Leave it to Windows or another mod
  - TaskbarBackgroundOpacity: 100
    $name: Opacity (%)
    $description: 0 is invisible. Default is 100.
    #! $min: 0
    #! $max: 100
    #! $format: slider
    #! $hideIf:
    #!   BackgroundStyle: none
  - TaskbarBackgroundFallbackColor: "{ThemeResource CardStrokeColorDefaultSolid}"
    $name: Solid color
    $description: |-
      For the solid style. The blurred one uses it while energy saver is on or Windows' transparency effects are off.
      #RRGGBB, #AARRGGBB or {ThemeResource Name}.
    #! $format: colorArgb
    #! $hideIf:
    #!   BackgroundStyle: none
  - TaskbarBackgroundBlurAmount: 30
    $name: Blur
    $description: From 0 to 100. 0 shows the solid color instead. Default is 30.
    #! $min: 0
    #! $max: 100
    #! $format: slider
    #! $showIf:
    #!   BackgroundStyle: blur
  - TaskbarBackgroundTint: 0
    $name: Tint (%)
    $description: How much of the tint color is laid over the blur. 100 shows the solid color instead. Default is 0.
    #! $min: 0
    #! $max: 100
    #! $format: slider
    #! $showIf:
    #!   BackgroundStyle: blur
  - TaskbarBackgroundTintColor: "{ThemeResource CardStrokeColorDefaultSolid}"
    $name: Tint color
    $description: |-
      #RRGGBB or {ThemeResource Name}.
      {ThemeResource SystemBaseHighColor} is white in dark mode and black in light mode.
    #! $format: colorRgb
    #! $showIf:
    #!   BackgroundStyle: blur
  - TaskbarBackgroundLuminosity: 20
    $name: Luminosity (%)
    $description: Evens out the brightness behind the taskbar. Higher looks more solid, lower more like glass. Default is 20.
    #! $min: 0
    #! $max: 100
    #! $format: slider
    #! $showIf:
    #!   BackgroundStyle: blur
  - TaskbarBackgroundTintSaturation: 200
    $name: Saturation (%)
    $description: 0 is gray, 100 is unchanged, up to 500 is more colorful. Default is 200.
    #! $min: 0
    #! $max: 500
    #! $format: slider
    #! $showIf:
    #!   BackgroundStyle: blur
  - TaskbarBackgroundInversion: 10
    $name: Inversion (%)
    $description: Inverts the colors behind the taskbar for more contrast. 0 is off, 100 shows the solid color instead. Default is 10.
    #! $min: 0
    #! $max: 100
    #! $format: slider
    #! $showIf:
    #!   BackgroundStyle: blur
  $name: Background
- Lines:
  - TaskbarBorderThickness: 8
    $name: Border thickness
    $description: In tenths of a pixel, so 8 is 0.8. 0 is no border; the dividers stay. Default is 8.
    #! $min: 0
    #! $max: 100
    #! $hideIf:
    #!   Background.BackgroundStyle: none
  - TaskbarBorderColorHex: "#ffffff"
    $name: Color
    $description: "For the border and the dividers, as #RRGGBB."
    #! $format: colorRgb
  - TaskbarBorderOpacity: 10
    $name: Opacity (%)
    $description: For the border and the dividers. Default is 10.
    #! $min: 0
    #! $max: 100
    #! $format: slider
  - TrayAreaDivider: false
    $name: Divider before the tray
    $description: Default is off.
  - DividedAppNames: ""
    $name: Apps with a divider
    $description: |-
      Names or parts of names, separated by a semicolon. Regular expressions work, and upper or lower case doesn't matter.
      Example: Steam; Notepad\+\+; Settings
  - AppsDividerAlignment: right
    $name: Side of the app's divider
    $options:
    - left: Left of the app
    - right: Right of the app
  - AppsDividerThickness: 8
    $name: Divider thickness
    $description: In tenths of a pixel, so 8 is 0.8. Default is 8.
    #! $min: 0
    #! $max: 100
  - AppsDividerVerticalScale: 40
    $name: Divider height (%)
    $description: Share of the taskbar's height. Default is 40.
    #! $min: 0
    #! $max: 100
    #! $format: slider
  $name: Border and dividers
- Flyouts:
  - MoveFlyoutStartMenu: true
    $name: Start and Search open at the Start button
    $description: So does the Start button's right-click menu. Default is on.
  - StartMenuOnActiveMonitor: true
    $name: The Win key opens Start on the monitor in use
    $description: The one with the window you are working in, or under the mouse when the desktop or a taskbar has focus. Off is always the main display. Default is on.
  - NotificationCenter: taskbar
    $name: Notification Center opens
    $options:
    - taskbar: At the taskbar's right end
    - primaryOnly: At the taskbar's right end, on the main display only
    - windows: Where Windows puts it
  - MoveFlyoutControlCenter: true
    $name: Quick Settings open at the taskbar's right end
    $description: The panel with network, volume and battery. Default is on.
  - MoveTrayContextMenus: true
    $name: Tray and clock menus open at the taskbar's right end
    $description: The right-click menus of the clock, network, volume, battery and language. Default is on.
  - MoveFlyoutKeyboardLayout: true
    $name: The keyboard layout list opens above the language indicator
    $description: Above the tray on a monitor without the indicator. Default is on.
  - AlignFlyoutInner: true
    $name: Keep flyouts inside the taskbar's ends
    $description: Off centers Start and Search on the Start button, and Notification Center and Quick Settings on the taskbar's right end. Default is on.
  $name: Start, flyouts and menus
- AutoHide:
  - AutoHideShowUnderTaskbarOnly: true
    $name: Comes back only from under the taskbar
    $description: The mouse has to reach the screen edge under the taskbar. Off is anywhere along that edge. Default is on.
  - AutoHideOnlyWhenCovered: true
    $name: Hides only when a window touches the taskbar
    $description: For the mod "Taskbar auto-hide when maximized". Windows and notifications beside the taskbar no longer hide it. Default is on.
  $name: Auto-hide
- LogFlyoutPlacement: false
  $name: Log flyout placement to a file
  $description: For finding placement bugs. Adds a line to windhawk_popup_log.txt in %TEMP% each time Start, Search, a flyout or a taskbar menu opens. Default is off.
*/
// ==/WindhawkModSettings==
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////  .___________..______    __    ______   ______   .__   __.      _______. __   ________   _______   ////
////  |           ||   _  \  |  |  /      | /  __  \  |  \ |  |     /       ||  | |       /  |   ____|  ////
////  `---|  |----`|  |_)  | |  | |  ,----'|  |  |  | |   \|  |    |   (----`|  | `---/  /   |  |__     ////
////      |  |     |   _  <  |  | |  |     |  |  |  | |  . `  |     \   \    |  |    /  /    |   __|    ////
////      |  |     |  |_)  | |  | |  `----.|  `--'  | |  |\   | .----)   |   |  |   /  /----.|  |____   ////
////      |__|     |______/  |__|  \______| \______/  |__| \__| |_______/    |__|  /________||_______|  ////
////                                                                                                    ////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <windhawk_utils.h>
#undef GetCurrentTime
#include <initguid.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <atomic>
#include <cmath>
#include <functional>
#include <limits>
#include <mutex>
#include <optional>
#include <regex>
#include <string>
#include <string_view>
#include <unordered_map>
using namespace winrt::Windows::UI::Xaml;
struct {
    int taskbarHeight;
    int iconSize;
    int taskbarButtonWidth;
    int iconSizeSmall;
    int taskbarButtonWidthSmall;
} g_settings_tbiconsize;
std::atomic<bool> g_systemTrayModuleHooked;
std::atomic<bool> g_taskbarViewDllLoadedTBIconSize;
std::atomic<bool> g_searchUxUiDllLoaded;
std::atomic<bool> g_applyingSettings;
std::atomic<bool> g_pendingMeasureOverride;
std::atomic<bool> g_unloading;
std::atomic<int> g_hookCallCounter;
bool g_hasDynamicIconScaling;
std::atomic<bool> g_smallIconSize;
int g_originalTaskbarHeight;
int g_taskbarHeight;
std::atomic<DWORD> g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId;
bool g_inSystemTrayController_UpdateFrameSize;
bool g_taskbarButtonWidthCustomized;
constexpr int kDefaultTaskbarHeight = 74;
constexpr int kDefaultTaskbarIconSize = 42;
constexpr int kDefaultTaskbarButtonSize = 72;
constexpr int kDefaultTaskbarOffsetY = 6;
constexpr int kSystemSmallTaskbarIconSize = 16;
constexpr int kSystemMediumTaskbarIconSize = 24;
constexpr int kSystemSmallTaskbarButtonSize = 32;
constexpr int kSystemMediumTaskbarButtonSize = 44;
constexpr int kMinTaskbarHeight = kSystemMediumTaskbarButtonSize;
constexpr int kMaxTaskbarHeight = 200;
constexpr int kMinTaskbarButtonSize = kSystemMediumTaskbarButtonSize;
constexpr int kMaxTaskbarButtonSize = 300;
constexpr int kMinTaskbarIconSize = 8;
constexpr int kMaxTaskbarIconSize = 300;
constexpr int kMinTrayIconSize = 15;
constexpr int kMinTrayButtonSize = 20;
constexpr double kLayoutToleranceDip = 0.5;
constexpr int kTaskbarMeasurePollIntervalMs = 100;
constexpr int kTaskbarMeasureOverrideTimeoutMs = 10000;
constexpr int kHookDrainPollIntervalMs = 100;
constexpr int kHookDrainTimeoutMs = 10000;
bool WaitForConditionWithTimeout(std::function<bool()> condition,
                                 int timeoutMs,
                                 int pollIntervalMs);
FrameworkElement TryQueryFrameworkElement(IUnknown* unknown,
                                          PCWSTR context = L"FrameworkElement") {
    if (!unknown) {
        return nullptr;
    }
    FrameworkElement element{nullptr};
    try {
        HRESULT hr = unknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                             winrt::put_abi(element));
        if (FAILED(hr) || !element) {
            if (context) {
                Wh_Log(L"%s QueryInterface failed: %08X", context, hr);
            }
            return nullptr;
        }
    } catch (winrt::hresult_error const& ex) {
        if (context) {
            Wh_Log(L"%s QueryInterface threw %08X: %s", context, ex.code(), ex.message().c_str());
        }
        return nullptr;
    } catch (...) {
        if (context) {
            Wh_Log(L"%s QueryInterface threw: %08X", context, winrt::to_hresult());
        }
        return nullptr;
    }
    return element;
}
int ClampInt(int value, int minValue, int maxValue) {
    return value < minValue ? minValue : (value > maxValue ? maxValue : value);
}
int ReadPositiveIntSettingOrDefault(const wchar_t* key, int defaultValue) {
    int value = Wh_GetIntSetting(key);
    return value > 0 ? value : defaultValue;
}
// Fork addition: whether a setting with a list of options is set to this one.
bool IsSettingOptionTai(const wchar_t* key, const wchar_t* option) {
    const wchar_t* value = Wh_GetStringSetting(key);
    const bool chosen = value && _wcsicmp(value, option) == 0;
    if (value) {
        Wh_FreeStringSetting(value);
    }
    return chosen;
}
int GetMaxTaskbarIconSizeForLayout(int taskbarHeight, int taskbarButtonSize) {
    int maxIconSize = std::min(kMaxTaskbarIconSize, std::min(taskbarHeight, taskbarButtonSize));
    return std::max(kMinTaskbarIconSize, maxIconSize);
}
double* double_48_value_Original;
typedef enum MONITOR_DPI_TYPE {
    MDT_EFFECTIVE_DPI = 0,
    MDT_ANGULAR_DPI = 1,
    MDT_RAW_DPI = 2,
    MDT_DEFAULT = MDT_EFFECTIVE_DPI
} MONITOR_DPI_TYPE;
#include <mutex>
#include <regex>
struct ModSettings {
  int userDefinedTrayTaskGap;
  int userDefinedTaskbarBackgroundHorizontalPadding;
  unsigned int userDefinedTaskbarOffsetY;
  unsigned int userDefinedTaskbarHeight;
  unsigned int userDefinedTaskbarIconSize;
  unsigned int userDefinedTrayIconSize;  // 0: Windows' own
  unsigned int userDefinedTaskbarButtonSize;
  unsigned int userDefinedTrayButtonSize;  // 0: Windows' own
  float userDefinedTaskbarCornerRadius;
  unsigned int userDefinedTaskButtonCornerRadius;
  bool userDefinedFlatTaskbarBottomCorners;
  unsigned int userDefinedTaskbarBackgroundOpacity;
  unsigned int userDefinedTaskbarBackgroundTint;
  unsigned int userDefinedTaskbarBackgroundLuminosity;
  unsigned int userDefinedTaskbarBackgroundBlurAmount;
  std::wstring userDefinedTaskbarBackgroundTintColor;
  unsigned int userDefinedTaskbarBackgroundTintSaturation;
  unsigned int userDefinedTaskbarBackgroundInversion;
  std::wstring userDefinedTaskbarBackgroundFallbackColor;
  uint8_t userDefinedTaskbarBorderOpacity;
  double userDefinedTaskbarBorderThickness;
  bool userDefinedFullWidthTaskbarBackground;
  bool userDefinedCenterTaskItems;
  int userDefinedTaskbarWidthPercent;
  bool userDefinedIgnoreShowDesktopButton;
  bool userDefinedTrayAreaDivider;
  unsigned int borderColorR, borderColorG, borderColorB;
  std::vector<std::wregex> compiledDividedAppPatterns;
  bool userDefinedAlignFlyoutInner;
  bool userDefinedNotificationCenterPrimaryOnly;
  bool userDefinedAutoHideShowUnderTaskbarOnly;
  bool userDefinedAutoHideOnlyWhenCovered;
  bool userDefinedCustomizeTaskbarBackground;
  bool userDefinedDisableCustomBlurBackground;
  double userDefinedAppsDividerThickness;
  float userDefinedAppsDividerVerticalScale{0.7};
  bool userDefinedDividerLeftAligned=false;
};
ModSettings g_settings;
std::recursive_mutex g_settingsMutex;
bool GetUserDefinedAlignFlyoutInner() {
  std::lock_guard<std::recursive_mutex> lock(g_settingsMutex);
  return g_settings.userDefinedAlignFlyoutInner;
}
// Fork addition. Read from the DwmSetWindowAttribute flyout hook, which runs on
// another thread and must take g_settingsMutex rather than touching g_settings
// directly.
bool GetUserDefinedNotificationCenterPrimaryOnly() {
  std::lock_guard<std::recursive_mutex> lock(g_settingsMutex);
  return g_settings.userDefinedNotificationCenterPrimaryOnly;
}
// Fork addition: see TaskbarRevealZoneTai.
bool GetUserDefinedAutoHideShowUnderTaskbarOnly() {
  std::lock_guard<std::recursive_mutex> lock(g_settingsMutex);
  return g_settings.userDefinedAutoHideShowUnderTaskbarOnly;
}
// Fork addition: see TaskbarIslandTai.
bool GetUserDefinedAutoHideOnlyWhenCovered() {
  std::lock_guard<std::recursive_mutex> lock(g_settingsMutex);
  return g_settings.userDefinedAutoHideOnlyWhenCovered;
}
#include <cstdint>
#include <cstdio>
#include <cwchar>
#include <memory>
#include <mutex>
#include <vector>
struct TaskbarChildStyleCache {
  uint64_t generation{0};
  uint64_t signature{0};
  bool valid{false};
};
// Fork addition: keeps a taskbar's clip wide until its island has shrunk.
//
// The clip (see UpdateTaskbarWindowRegion) is cut to the island's final
// outline, and was as soon as a pass found that the island has to shrink. The
// background, the buttons and the tray only start to glide there then, so both
// ends of the island were cut off square for the length of the glide, with half
// of the Start button at one end and of the clock at the other. Now the clip
// covers the old outline and the new one until the glide is over.
struct TaskbarClipHoldTai {
  // The island's final span, and the clip's, in the pixels of the window's
  // region. The clip's is the wider one while releaseMs is set.
  int islandLeft = 0;
  int islandRight = 0;
  int clipLeft = 0;
  int clipRight = 0;
  // The window's width they belong to.
  int windowWidth = 0;
  // When the clip goes to the island's span, by DelayedApplyNowMs. 0 once it
  // is there.
  int64_t releaseMs = 0;
};
struct TaskbarState {
  std::recursive_mutex mutex;
  std::chrono::steady_clock::time_point lastApplyStyleTime{};
  struct Data {
    int childrenCount;
    int rightMostEdge;
    unsigned int childrenWidth;
  } lastTaskbarData{};
  unsigned int lastChildrenWidthTaskbar{0};
  unsigned int lastTrayFrameWidth{0};
  float lastTargetWidth{0};
  float lastTargetOffsetX{0};
  float lastTargetOffsetY{0};
  float initOffsetX{-1};
  bool wasOverflowing{false};
  // Fork addition: the bounds of the island clip ApplyStyle last set on the
  // taskbar window (UpdateTaskbarWindowRegion), empty when none, and its corner
  // radius in DIPs, which the window's region bounds cannot show a change of.
  RECT lastRegionBox{};
  float lastRegionCorner{-1.0f};
  TaskbarClipHoldTai clipHold;
  uintptr_t lastOverflowButtonIdentity{0};
  bool overflowButtonSuppressionKnown{false};
  bool overflowButtonSuppressed{false};
  float lastStartButtonXCalculated=0.0f;
  float lastStartButtonXActual=0.0f;
  float lastStartButtonAnchorLeft{0.0f};
  float lastStartButtonAnchorTop{0.0f};
  float lastStartButtonAnchorWidth{0.0f};
  float lastStartButtonAnchorHeight{0.0f};
  bool hasLastStartButtonAnchorRect{false};
  float stableStartButtonAnchorLeft{0.0f};
  float stableStartButtonAnchorTop{0.0f};
  float stableStartButtonAnchorWidth{0.0f};
  float stableStartButtonAnchorHeight{0.0f};
  bool hasStableStartButtonAnchorRect{false};
  int startButtonAnchorStablePasses{0};
  float lastRootWidth=0.0f;
  float lastTargetTaskFrameOffsetX=0.0f;
  bool hasLastTargetTaskFrameOffsetX{false};
  float lastTargetTaskbarIslandScale{1.0f};
  float lastTaskbarIslandScaleCenterX{0.0f};
  bool hasLastTargetTaskbarIslandScale{false};
  // Fork addition: the TaskbarWidth the clamp was last logged for, so a value
  // that has to be clamped does not write a log line on every layout pass.
  int lastLoggedTaskbarWidthAsked{-1};
  float lastLoggedTaskbarWidthApplied{-1.0f};
  float lastObservedRootWidth{0.0f};
  float lastObservedRootHeight{0.0f};
  float lastObservedRasterizationScale{0.0f};
  float lastObservedTaskFrameWidth{0.0f};
  float lastObservedTaskFrameHeight{0.0f};
  bool hasLastDisplayGeometrySignature{false};
  float lastTargetTrayOffsetX{0.0f};
  bool hasLastTargetTrayOffsetX{false};
  float lastTargetWidgetOffsetX{0.0f};
  float lastTargetWidgetOffsetY{0.0f};
  bool hasLastTargetWidgetOffset{false};
  float lastLeftMostEdgeTray{0};
  int lastRightMostEdgeTray{0};
  float lastBackgroundShapeTargetWidth{0.0f};
  float lastBackgroundShapeTargetHeight{0.0f};
  float lastBackgroundShapeTargetOffsetX{0.0f};
  float lastBackgroundShapeTargetOffsetY{0.0f};
  float backgroundAnimationFromWidth{0.0f};
  float backgroundAnimationToWidth{0.0f};
  float backgroundAnimationFromOffsetX{0.0f};
  float backgroundAnimationToOffsetX{0.0f};
  float backgroundAnimationFromOffsetY{0.0f};
  float backgroundAnimationToOffsetY{0.0f};
  int64_t backgroundAnimationStartMs{0};
  uintptr_t backgroundFillIdentity{0};
  uint64_t lastBackgroundStyleGeneration{0};
  bool hasCustomTaskbarBackgroundVisuals{false};
  uint64_t lastDimensionInvalidationGeneration{0};
  TaskbarChildStyleCache taskbarChildStyleCache;
  TaskbarChildStyleCache trayChildStyleCache;
  // Fork addition: COM identity of the taskbar XAML this state was built for.
  // See GetOrCreateTaskbarState.
  uintptr_t xamlRootIdentity{0};
  // Fork addition: the tray layout last logged for this taskbar: -1 none yet,
  // 0 the tray beside the taskbar frame, 1 the tray in the frame's repeater.
  // See GetTrayItemFrameTai.
  int loggedTrayLayoutTai{-1};
};
struct TaskbarFlyoutStateSnapshot {
  float lastStartButtonXCalculated{0.0f};
  float lastRootWidth{0.0f};
  float lastTargetWidth{0.0f};
  float lastLeftMostEdgeTray{0.0f};
  int lastRightMostEdgeTray{0};
};
static std::mutex g_taskbarStatesMutex;
static std::unordered_map<std::wstring, std::shared_ptr<TaskbarState>> g_taskbarStates;
static std::atomic<uint64_t> g_dimensionInvalidationGeneration{1};
static std::atomic<uint64_t> g_taskbarChildStyleGeneration{1};
static std::atomic<uintptr_t> g_recentTaskbarInvocationMonitor{0};
static std::atomic<ULONGLONG> g_recentTaskbarInvocationTime{0};
bool IsTaskbarWindowClassTai(HWND window) {
  if (!window) {
    return false;
  }
  wchar_t className[64]{};
  if (!GetClassNameW(window, className, ARRAYSIZE(className))) {
    return false;
  }
  return _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
         _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
}
// Fork addition: the monitor a taskbar belongs to. Explorer records it on every
// taskbar window as the "TaskbarMonitor" property, which ApplySettingsTBIconSize
// already reads for the DPI. MonitorFromWindow is no substitute: an auto-hidden
// taskbar is parked almost entirely off its monitor, so with another monitor
// below it (a laptop under an external screen, upstream issue #32) it names that
// neighbour, and two taskbars get styled, and clipped, as one. The property can
// outlive its monitor during a display change, hence the fallback.
HMONITOR GetTaskbarMonitorTai(HWND taskbarWindow) {
  if (!taskbarWindow) {
    return nullptr;
  }
  HMONITOR monitor =
      reinterpret_cast<HMONITOR>(GetPropW(taskbarWindow, L"TaskbarMonitor"));
  MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
  if (monitor && GetMonitorInfoW(monitor, &monitorInfo)) {
    return monitor;
  }
  return MonitorFromWindow(taskbarWindow, MONITOR_DEFAULTTONEAREST);
}
// Fork addition: the taskbar window ApplyStyle is styling, set around the call
// by ApplySettingsFromTaskbarThread. ApplyStyle is only handed the taskbar's
// XAML, and UpdateTaskbarWindowRegion needs the window it belongs to.
thread_local HWND g_applyStyleTaskbarWindowTai = nullptr;
HMONITOR GetTaskbarMonitorFromPointTai(POINT point) {
  for (HWND window = WindowFromPoint(point); window;
       window = GetParent(window)) {
    if (IsTaskbarWindowClassTai(window)) {
      return GetTaskbarMonitorTai(window);
    }
  }
  struct EnumContext {
    POINT point;
    HMONITOR monitor;
  } context{point, nullptr};
  EnumWindows(
      [](HWND window, LPARAM lParam) -> BOOL {
        auto* context = reinterpret_cast<EnumContext*>(lParam);
        if (!context || !IsTaskbarWindowClassTai(window)) {
          return TRUE;
        }
        RECT rect{};
        if (GetWindowRect(window, &rect) &&
            PtInRect(&rect, context->point)) {
          context->monitor = GetTaskbarMonitorTai(window);
          return FALSE;
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&context));
  return context.monitor;
}
bool IsTaskbarInvocationInputMessageTai(UINT message) {
  switch (message) {
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_NCLBUTTONDOWN:
    case WM_NCLBUTTONUP:
    case WM_POINTERDOWN:
    case WM_POINTERUP:
    case WM_TOUCH:
      return true;
    default:
      return false;
  }
}
POINT GetCurrentMessagePointTai() {
  const DWORD messagePosition = GetMessagePos();
  return {
      static_cast<short>(LOWORD(messagePosition)),
      static_cast<short>(HIWORD(messagePosition)),
  };
}
void RecordTaskbarInvocationMonitorTai(HWND taskbarWindow, UINT message) {
  if (!IsTaskbarInvocationInputMessageTai(message)) {
    return;
  }
  HMONITOR monitor =
      GetTaskbarMonitorFromPointTai(GetCurrentMessagePointTai());
  if (!monitor && taskbarWindow) {
    monitor = GetTaskbarMonitorTai(taskbarWindow);
  }
  if (!monitor) {
    return;
  }
  g_recentTaskbarInvocationMonitor.store(
      reinterpret_cast<uintptr_t>(monitor), std::memory_order_release);
  g_recentTaskbarInvocationTime.store(GetTickCount64(),
                                      std::memory_order_release);
}
// Fork addition: the monitor a flyout window is laid out on, when all but a
// sliver of it sits on one monitor.
static HMONITOR GetFlyoutLayoutMonitorTai(HWND flyoutWindow) {
  RECT windowRect{};
  if (!flyoutWindow || !GetWindowRect(flyoutWindow, &windowRect)) {
    return nullptr;
  }
  HMONITOR monitor = MonitorFromRect(&windowRect, MONITOR_DEFAULTTONULL);
  MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
  RECT overlap{};
  if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo) ||
      !IntersectRect(&overlap, &windowRect, &monitorInfo.rcMonitor)) {
    return nullptr;
  }
  const long long windowArea =
      static_cast<long long>(windowRect.right - windowRect.left) *
      (windowRect.bottom - windowRect.top);
  const long long overlapArea =
      static_cast<long long>(overlap.right - overlap.left) *
      (overlap.bottom - overlap.top);
  if (windowArea <= 0 || overlapArea * 10 < windowArea * 9) {
    return nullptr;
  }
  return monitor;
}
// Fork addition: where the redesigned Start menu draws its panel.
//
// The Start menu Windows rolled out in 2025 (StartMenu.dll) has a window as
// wide as its monitor and draws its panel inside it: in the middle with
// Windows' own taskbar alignment set to Center, at the left with Left. About
// 0.2 s after the window is shown, Start gives it a window region that cuts it
// down to the panel. The DWM hook placed the window as if it were the panel,
// and a window as wide as the monitor could only move a few pixels, so Start
// kept opening where Windows puts it, in the middle of the screen. Resizing
// the window to the panel would make Start lay itself out again for the new
// size. Instead the Start menu's process records where its region puts the
// panel (see RecordStartMenuFrameFromRegionTai), and the DWM hook slides the
// whole window so the panel lands where the Search panel opens. The window
// keeps its size, so Start's layout is untouched.
//
// The region comes after the window is shown, so a record is from an earlier
// open. Records are kept per window width and DPI, not per monitor: the
// panel's place across the window follows only those, and Windows renames
// monitors (DISPLAY1 and DISPLAY2 trade names when a screen is turned off and
// on again), which gave each screen the other's record and an open in the
// middle. A window with no record yet is placed by a guess from the last panel
// stored (see GuessStartMenuFrameTai). So only the very first open, with
// nothing stored, shows the panel where Windows put it, and the first after
// the panel changes size is placed for its old size.
struct StartMenuFrameRecordTai {
  int32_t version;
  int32_t windowWidth;
  int32_t windowHeight;
  int32_t dpi;
  // Physical pixels from the window's left edge.
  int32_t frameLeft;
  int32_t frameRight;
};
constexpr int32_t kStartMenuFrameRecordVersionTai = 1;
// The last panel stored, for a window of any width and DPI.
constexpr wchar_t kLastStartMenuFrameValueNameTai[] = L"startMenuFrame_last";
static std::wstring GetStartMenuFrameValueNameTai(int windowWidth, UINT dpi) {
  return L"startMenuFrame_" + std::to_wstring(windowWidth) + L"px_" +
         std::to_wstring(dpi) + L"dpi";
}
// In the Start menu's process: stores where the panel is in a window of this
// width and DPI, unless that is already stored, and keeps it as the last panel
// stored. The monitor is only logged.
void StoreStartMenuFrameTai(const std::wstring& monitorName,
                            int windowWidth,
                            int windowHeight,
                            UINT dpi,
                            int frameLeft,
                            int frameRight) {
  const StartMenuFrameRecordTai record{
      kStartMenuFrameRecordVersionTai, windowWidth, windowHeight,
      static_cast<int32_t>(dpi),       frameLeft,   frameRight};
  const std::wstring valueName =
      GetStartMenuFrameValueNameTai(windowWidth, dpi);
  StartMenuFrameRecordTai stored{};
  bool storedNow = false;
  if (Wh_GetBinaryValue(valueName.c_str(), &stored, sizeof(stored)) !=
          sizeof(stored) ||
      stored.version != record.version ||
      stored.windowWidth != record.windowWidth || stored.dpi != record.dpi ||
      stored.frameLeft != record.frameLeft ||
      stored.frameRight != record.frameRight) {
    if (Wh_SetBinaryValue(valueName.c_str(), &record, sizeof(record))) {
      storedNow = true;
      Wh_Log(L"[StartMenu] %s: panel at %d-%d in a %dx%d window, DPI %u",
             monitorName.c_str(), frameLeft, frameRight, windowWidth,
             windowHeight, dpi);
    }
  }
  // Also written when it's missing, so a panel stored before it was kept
  // becomes the last one.
  StartMenuFrameRecordTai last{};
  if (storedNow ||
      Wh_GetBinaryValue(kLastStartMenuFrameValueNameTai, &last,
                        sizeof(last)) != sizeof(last) ||
      last.version != kStartMenuFrameRecordVersionTai) {
    Wh_SetBinaryValue(kLastStartMenuFrameValueNameTai, &record,
                      sizeof(record));
  }
}
// In Explorer: the stored panel for a window of this width and DPI, if there
// is one. The window's height is left out: the panel's place across the
// window follows its width, and the height can differ from one open to the
// next.
bool GetStartMenuFrameTai(int windowWidth,
                          UINT dpi,
                          int* frameLeft,
                          int* frameWidth) {
  StartMenuFrameRecordTai record{};
  if (Wh_GetBinaryValue(GetStartMenuFrameValueNameTai(windowWidth, dpi).c_str(),
                        &record, sizeof(record)) != sizeof(record) ||
      record.version != kStartMenuFrameRecordVersionTai ||
      record.windowWidth != windowWidth ||
      record.dpi != static_cast<int32_t>(dpi) || record.frameLeft < 0 ||
      record.frameRight <= record.frameLeft ||
      record.frameRight > windowWidth) {
    return false;
  }
  *frameLeft = record.frameLeft;
  *frameWidth = record.frameRight - record.frameLeft;
  return true;
}
// In Explorer, for a window as wide as its monitor with no record: where the
// panel is likely to be, from the last panel stored. The panel keeps its size
// in effective pixels (it was the same on screens 1707 and 2560 effective
// pixels wide) and its place: in the middle of the window, or as far from the
// nearer edge, as with Windows' taskbar alignment set to Left. Where Start
// draws it at another size, that one open is a little off.
bool GuessStartMenuFrameTai(int windowWidth,
                            UINT dpi,
                            int* frameLeft,
                            int* frameWidth) {
  StartMenuFrameRecordTai last{};
  if (windowWidth <= 0 || dpi == 0 ||
      Wh_GetBinaryValue(kLastStartMenuFrameValueNameTai, &last,
                        sizeof(last)) != sizeof(last) ||
      last.version != kStartMenuFrameRecordVersionTai || last.dpi <= 0 ||
      last.frameLeft < 0 || last.frameRight <= last.frameLeft ||
      last.frameRight > last.windowWidth) {
    return false;
  }
  const int width = MulDiv(last.frameRight - last.frameLeft,
                           static_cast<int>(dpi), last.dpi);
  const int leftGap = last.frameLeft;
  const int rightGap = last.windowWidth - last.frameRight;
  int left = 0;
  if (leftGap - rightGap >= -3 && leftGap - rightGap <= 3) {
    left = (windowWidth - width) / 2;
  } else if (leftGap < rightGap) {
    left = MulDiv(leftGap, static_cast<int>(dpi), last.dpi);
  } else {
    left = windowWidth - width -
           MulDiv(rightGap, static_cast<int>(dpi), last.dpi);
  }
  if (width <= 0 || left < 0 || left + width > windowWidth) {
    return false;
  }
  Wh_Log(L"[StartMenu] guessed the panel at %d-%d in a %d px window at DPI %u, "
         L"from %d-%d in a %d px window at DPI %d",
         left, left + width, windowWidth, dpi, last.frameLeft, last.frameRight,
         last.windowWidth, last.dpi);
  *frameLeft = left;
  *frameWidth = width;
  return true;
}
// Fork addition: the Start menu window as the DWM hook last slid it (see
// StartMenuFrameRecordTai). The slide can leave up to half of the window on
// the next monitor or past the screen's edge, and GetFlyoutLayoutMonitorTai
// then finds no monitor: it wants all but a sliver of the window on one.
// Windows moves the window again only when it opens Start on another monitor
// or the monitor's layout changes, so while the window is still where the
// hook put it, it is still laid out for the monitor it was placed on.
struct StartMenuPlacementTai {
  HWND window;
  RECT rect;
  HMONITOR monitor;
};
static std::mutex g_startMenuPlacementMutexTai;
static StartMenuPlacementTai g_startMenuPlacementTai{};
void RememberStartMenuPlacementTai(HWND window,
                                   const RECT& rect,
                                   HMONITOR monitor) {
  std::lock_guard<std::mutex> lock(g_startMenuPlacementMutexTai);
  g_startMenuPlacementTai = {window, rect, monitor};
}
static HMONITOR GetPlacedStartMenuMonitorTai(HWND window) {
  StartMenuPlacementTai placement;
  {
    std::lock_guard<std::mutex> lock(g_startMenuPlacementMutexTai);
    placement = g_startMenuPlacementTai;
  }
  RECT rect{};
  MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
  if (!window || window != placement.window ||
      !GetWindowRect(window, &rect) || !EqualRect(&rect, &placement.rect) ||
      !GetMonitorInfoW(placement.monitor, &monitorInfo)) {
    return nullptr;
  }
  return placement.monitor;
}
// Fork addition: which flyout ResolveFlyoutMonitorTai is placing.
enum class FlyoutKindTai { StartMenu, Search, NotificationCenter };
static std::atomic<uintptr_t> g_lastStartMenuMonitorTai{0};
static std::atomic<ULONGLONG> g_lastStartMenuTimeTai{0};
// Called as a flyout is shown; the DWM hook leaves hides alone.
HMONITOR ResolveFlyoutMonitorTai(HWND flyoutWindow, FlyoutKindTai kind) {
  // Fork addition. The guesses further down take the monitor of a taskbar
  // under the cursor. Search needs them: Windows opens it on the monitor the
  // Start menu last used (SearchAppDesktopExperienceView asks the launcher),
  // not the one whose Search button was clicked. The Start menu and the
  // Notification Center must not have them. Windows lays those out for the
  // monitor it opens them on, the Start menu across the whole width above the
  // taskbar, and a Start menu opened with the Win key while the cursor rested
  // over another monitor's taskbar was moved there with that layout and drawn
  // part-way across it. They stay where Windows put them, and Search opening
  // with the Start menu, as its search pane, goes with it.
  constexpr ULONGLONG kStartMenuSearchPaneTtlMs = 500;
  if (kind != FlyoutKindTai::Search) {
    HMONITOR monitor = kind == FlyoutKindTai::StartMenu
                           ? GetPlacedStartMenuMonitorTai(flyoutWindow)
                           : nullptr;
    if (!monitor) {
      monitor = GetFlyoutLayoutMonitorTai(flyoutWindow);
    }
    if (monitor) {
      if (kind == FlyoutKindTai::StartMenu) {
        g_lastStartMenuMonitorTai.store(reinterpret_cast<uintptr_t>(monitor),
                                        std::memory_order_release);
        g_lastStartMenuTimeTai.store(GetTickCount64(),
                                     std::memory_order_release);
      }
      return monitor;
    }
  } else {
    const ULONGLONG startMenuTime =
        g_lastStartMenuTimeTai.load(std::memory_order_acquire);
    const ULONGLONG now = GetTickCount64();
    HMONITOR startMenuMonitor = reinterpret_cast<HMONITOR>(
        g_lastStartMenuMonitorTai.load(std::memory_order_acquire));
    MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
    if (startMenuTime && now >= startMenuTime &&
        now - startMenuTime <= kStartMenuSearchPaneTtlMs &&
        startMenuMonitor && GetMonitorInfoW(startMenuMonitor, &monitorInfo)) {
      return startMenuMonitor;
    }
  }
  constexpr DWORD kInvocationMessageTtlMs = 2500;
  const DWORD messageTime = static_cast<DWORD>(GetMessageTime());
  if (messageTime &&
      GetTickCount() - messageTime <= kInvocationMessageTtlMs) {
    if (HMONITOR monitor =
            GetTaskbarMonitorFromPointTai(GetCurrentMessagePointTai())) {
      return monitor;
    }
  }
  constexpr ULONGLONG kInvocationMonitorTtlMs = 2500;
  const ULONGLONG invocationTime =
      g_recentTaskbarInvocationTime.load(std::memory_order_acquire);
  const ULONGLONG now = GetTickCount64();
  if (invocationTime && now >= invocationTime &&
      now - invocationTime <= kInvocationMonitorTtlMs) {
    HMONITOR monitor = reinterpret_cast<HMONITOR>(
        g_recentTaskbarInvocationMonitor.load(std::memory_order_acquire));
    MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
    if (monitor && GetMonitorInfoW(monitor, &monitorInfo)) {
      return monitor;
    }
  }
  return flyoutWindow
             ? MonitorFromWindow(flyoutWindow, MONITOR_DEFAULTTONEAREST)
             : nullptr;
}
// Fork addition: the DWM hook moves the Start menu, Search and Notification
// Center windows, which belong to other processes, just before Explorer shows
// them. A plain SetWindowPos on another thread's window waits, with no time
// limit, until that thread handles it. The hook runs on an Explorer thread
// that Start and app launches wait on, so a flyout process that was suspended,
// or itself waiting on Explorer, could freeze Start until Explorer was
// restarted; twice Start froze right after Search was placed. So the move is
// queued, as Windows queues its own moves of these windows. Then a WM_NULL
// gives the window's thread a short while to catch up. Both are handled when
// the thread next reads its messages, so once it answers, the move has landed
// or lands a fraction of a millisecond later, well before the window's first
// frame. A thread that doesn't answer in time applies the move when it runs
// again. While waiting, this thread handles messages sent to it, as it did
// inside SetWindowPos. A queued move can land after the window's own moves
// and resizes, so the size is only passed on when it changes: Search sizes
// its window once, the first time it's shown, and a queued move that passed
// on the size read before that would make the window cover the monitor again,
// for good.
void MoveFlyoutWindowTai(HWND window, int x, int y, int cx, int cy) {
  constexpr UINT kCatchUpTimeoutMs = 250;
  UINT flags = SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS;
  RECT rect;
  if (GetWindowRect(window, &rect) && rect.right - rect.left == cx &&
      rect.bottom - rect.top == cy) {
    flags |= SWP_NOSIZE;
  }
  SetWindowPos(window, nullptr, x, y, cx, cy, flags);
  SendMessageTimeoutW(window, WM_NULL, 0, 0, SMTO_NORMAL | SMTO_ABORTIFHUNG,
                      kCatchUpTimeoutMs, nullptr);
}
// Fork addition: as the mod unloads, puts a Start menu window the DWM hook
// slid (see StartMenuFrameRecordTai) back at its monitor's left edge, where
// Windows has it. Windows doesn't move the window while Start keeps opening
// on the same monitor, so Start would otherwise keep opening where the mod
// put it.
void RestoreStartMenuPlacementTai() {
  StartMenuPlacementTai placement;
  {
    std::lock_guard<std::mutex> lock(g_startMenuPlacementMutexTai);
    placement = g_startMenuPlacementTai;
    g_startMenuPlacementTai = {};
  }
  RECT rect{};
  MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
  if (!placement.window || !GetWindowRect(placement.window, &rect) ||
      !EqualRect(&rect, &placement.rect) ||
      !GetMonitorInfoW(placement.monitor, &monitorInfo) ||
      rect.left == monitorInfo.rcMonitor.left) {
    return;
  }
  MoveFlyoutWindowTai(placement.window, monitorInfo.rcMonitor.left, rect.top,
                      rect.right - rect.left, rect.bottom - rect.top);
}
// Fork addition: xamlRootIdentity is the COM identity of the taskbar XAML being
// styled. States are filed by monitor name, but the taskbar behind a name can
// change: a monitor plugged back in gets a new taskbar, often under its old
// name, and moving the primary display moves the primary taskbar onto another
// monitor's name. Its state held the old taskbar's animation targets, and
// with the same size and scale, nothing marked them stale, so the new
// taskbar's island could be left where Windows put it. A taskbar the state was
// not built for gets a fresh one.
std::shared_ptr<TaskbarState> GetOrCreateTaskbarState(const std::wstring& monitorName,
                                                      uintptr_t xamlRootIdentity) {
  std::lock_guard<std::mutex> lock(g_taskbarStatesMutex);
  auto& state = g_taskbarStates[monitorName];
  if (!state || state->xamlRootIdentity != xamlRootIdentity) {
    state = std::make_shared<TaskbarState>();
    state->xamlRootIdentity = xamlRootIdentity;
  }
  return state;
}
std::vector<std::shared_ptr<TaskbarState>> GetTaskbarStatesSnapshot() {
  std::lock_guard<std::mutex> lock(g_taskbarStatesMutex);
  std::vector<std::shared_ptr<TaskbarState>> states;
  states.reserve(g_taskbarStates.size());
  for (const auto& [monitorName, state] : g_taskbarStates) {
    if (state) {
      states.push_back(state);
    }
  }
  return states;
}
bool TryGetTaskbarFlyoutStateSnapshot(
    const std::wstring& monitorName,
    TaskbarFlyoutStateSnapshot* snapshot) {
  if (!snapshot) {
    return false;
  }
  std::shared_ptr<TaskbarState> state;
  {
    std::lock_guard<std::mutex> lock(g_taskbarStatesMutex);
    auto it = g_taskbarStates.find(monitorName);
    if (it == g_taskbarStates.end() || !it->second) {
      return false;
    }
    state = it->second;
  }
  std::lock_guard<std::recursive_mutex> lock(state->mutex);
  snapshot->lastStartButtonXCalculated = state->lastStartButtonXCalculated;
  snapshot->lastRootWidth = state->lastRootWidth;
  snapshot->lastTargetWidth = state->lastTargetWidth;
  snapshot->lastLeftMostEdgeTray = state->lastLeftMostEdgeTray;
  snapshot->lastRightMostEdgeTray = state->lastRightMostEdgeTray;
  return true;
}
void ClearTaskbarStates() {
  std::lock_guard<std::mutex> lock(g_taskbarStatesMutex);
  g_taskbarStates.clear();
}
void RequestTaskbarDimensionInvalidation() {
  g_dimensionInvalidationGeneration.fetch_add(1, std::memory_order_acq_rel);
}
void RequestTaskbarChildStyleRefresh() {
  g_taskbarChildStyleGeneration.fetch_add(1, std::memory_order_acq_rel);
}
void ApplySettingsDebounced(int delayMs);
void ApplySettingsDebounced();
void ApplySettingsFromTaskbarThreadIfRequired();
void ApplySettingsFromTaskbarThreadImmediately();
void ApplySettingsFromTaskbarThreadGeometryChanged();
extern std::atomic<int> g_high_priority_dispatch_passes;
void RequestTaskbarButtonSizeRelayout();
void ArmInitialExplorerStyleApplyDelay();
void ScheduleInitialExplorerStyleApply();
int g_lastRecordedStartMenuWidth=0;
std::atomic<bool> g_already_requested_debounce_initializing = false;
STDAPI GetDpiForMonitor(HMONITOR hmonitor, MONITOR_DPI_TYPE dpiType, UINT* dpiX, UINT* dpiY);
#include <Windows.h>
bool IsStartMenuOrbLeftAligned() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                     LR"(Software\Microsoft\Windows\CurrentVersion\Explorer\Advanced)",
                      0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        if (RegQueryValueExW(hKey, L"TaskbarAl", nullptr, nullptr,
                             reinterpret_cast<LPBYTE>(&value), &size) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return value == 0;
        }
        RegCloseKey(hKey);
    }
    return false;
}
int GetFlyoutTaskbarBottomGapPx(float dpiScaleY) {
    std::lock_guard<std::recursive_mutex> lock(g_settingsMutex);
    if (g_unloading || g_settings.userDefinedFlatTaskbarBottomCorners ||
        g_settings.userDefinedFullWidthTaskbarBackground) {
        return 0;
    }
    int offsetY = static_cast<int>(g_settings.userDefinedTaskbarOffsetY);
    if (offsetY >= 0) {
        return 0;
    }
    return static_cast<int>((-offsetY * dpiScaleY) + 0.5f);
}
int GetFlyoutTaskbarHeightPx(float dpiScaleY) {
    std::lock_guard<std::recursive_mutex> lock(g_settingsMutex);
    int taskbarHeight = static_cast<int>(g_settings.userDefinedTaskbarHeight);
    if (taskbarHeight <= 0) {
        taskbarHeight = g_taskbarHeight > 0 ? g_taskbarHeight : kSystemMediumTaskbarButtonSize;
    }
    return std::max(1, static_cast<int>((taskbarHeight * dpiScaleY) + 0.5f));
}
int GetFlyoutInnerPaddingPx(float dpiScale) {
    std::lock_guard<std::recursive_mutex> lock(g_settingsMutex);
    if (dpiScale <= 0.0f) {
        dpiScale = 1.0f;
    }
    constexpr int kMaxFlyoutInnerPaddingDip = 32;
    const float logicalPadding =
        std::min<float>(kMaxFlyoutInnerPaddingDip,
                        static_cast<float>(g_settings.userDefinedTaskbarBackgroundHorizontalPadding) +
                            (g_settings.userDefinedTaskbarCornerRadius * 0.5f));
    return std::max(0, static_cast<int>((logicalPadding * dpiScale) + 0.5f));
}
bool IsVerticalTaskbar();
bool TryCalculateFlyoutYAboveTaskbar(const MONITORINFO& monitorInfo,
                                     int flyoutHeight,
                                     float dpiScaleY,
                                     int& y) {
    if (flyoutHeight <= 0 || dpiScaleY <= 0.0f || IsVerticalTaskbar()) {
        return false;
    }
    const int monitorTop = monitorInfo.rcMonitor.top;
    const int monitorBottom = monitorInfo.rcMonitor.bottom;
    if (monitorBottom <= monitorTop) {
        return false;
    }
    const int taskbarHeightPx = GetFlyoutTaskbarHeightPx(dpiScaleY);
    const int taskbarBottomGapPx = GetFlyoutTaskbarBottomGapPx(dpiScaleY);
    const int taskbarTop = monitorBottom - taskbarHeightPx - taskbarBottomGapPx;
    if (taskbarTop <= monitorTop) {
        return false;
    }
    y = taskbarTop - flyoutHeight;
    if (y < monitorTop) {
        y = monitorTop;
    }
    return true;
}
// ---------------------------------------------------------------------------
// Fork addition: mirror flyout placement decisions to a file, so multi-monitor
// and mixed-DPI issues can be diagnosed without DebugView attached. One line is
// appended per flyout open to %TEMP%\windhawk_popup_log.txt. Failures are
// silent by design -- diagnostics must never affect placement behaviour.
//
// Only while the LogFlyoutPlacement setting is on: the lines are written on
// Explorer's UI threads, about one a frame while the Notification Center opens.
// At 1 MB the file becomes windhawk_popup_log.old.txt, replacing the last one,
// and a new file is started.
std::atomic<bool> g_logFlyoutPlacementTai{false};
// Held while a line is written, so two threads never rename the file at once.
static std::mutex g_popupLogMutexTai;
// The caller holds g_popupLogMutexTai.
static FILE* OpenPopupLogFileTai() {
  if (!g_logFlyoutPlacementTai.load(std::memory_order_relaxed)) {
    return nullptr;
  }
  WCHAR logPath[MAX_PATH];
  const DWORD tempLength = GetEnvironmentVariableW(L"TEMP", logPath, MAX_PATH);
  if (!tempLength || tempLength >= MAX_PATH) {
    return nullptr;
  }
  WCHAR oldLogPath[MAX_PATH];
  if (wcscpy_s(oldLogPath, MAX_PATH, logPath) != 0 ||
      wcscat_s(logPath, MAX_PATH, L"\\windhawk_popup_log.txt") != 0 ||
      wcscat_s(oldLogPath, MAX_PATH, L"\\windhawk_popup_log.old.txt") != 0) {
    return nullptr;
  }
  constexpr ULONGLONG kMaxLogBytes = 1024 * 1024;
  WIN32_FILE_ATTRIBUTE_DATA attributes{};
  if (GetFileAttributesExW(logPath, GetFileExInfoStandard, &attributes) &&
      ((static_cast<ULONGLONG>(attributes.nFileSizeHigh) << 32) |
       attributes.nFileSizeLow) >= kMaxLogBytes) {
    MoveFileExW(logPath, oldLogPath, MOVEFILE_REPLACE_EXISTING);
  }
  FILE* f = nullptr;
  if (_wfopen_s(&f, logPath, L"a, ccs=UTF-8") != 0) {
    return nullptr;
  }
  return f;
}
// windowsRect is where Windows had the window before the mod moved it.
void LogFlyoutPlacementToFileTai(PCWSTR stage,
                                 PCWSTR monitorName,
                                 int target,
                                 UINT monitorDpiX,
                                 UINT monitorDpiY,
                                 UINT windowDpiX,
                                 UINT windowDpiY,
                                 RECT const& windowsRect,
                                 int x,
                                 int y,
                                 int cx,
                                 int cy,
                                 float lastStartButtonXCalculated,
                                 float lastRootWidth,
                                 float lastTargetWidth) {
  std::lock_guard<std::mutex> lock(g_popupLogMutexTai);
  FILE* f = OpenPopupLogFileTai();
  if (!f) {
    return;
  }
  SYSTEMTIME st{};
  GetLocalTime(&st);
  POINT cursorPos{};
  GetCursorPos(&cursorPos);
  fwprintf(f,
           L"%02d:%02d:%02d.%03d %s monitor=%s target=%d "
           L"monitorDpi=%ux%u windowDpi=%ux%u "
           L"windows=(x=%ld,y=%ld,cx=%ld,cy=%ld) "
           L"setPos=(x=%d,y=%d,cx=%d,cy=%d) cursor=(%ld,%ld) "
           L"tbState{startBtnX=%.2f rootW=%.2f targetW=%.2f}\n",
           st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, stage,
           monitorName, target, monitorDpiX, monitorDpiY, windowDpiX,
           windowDpiY, windowsRect.left, windowsRect.top,
           windowsRect.right - windowsRect.left,
           windowsRect.bottom - windowsRect.top, x, y, cx, cy, cursorPos.x,
           cursorPos.y, lastStartButtonXCalculated, lastRootWidth,
           lastTargetWidth);
  fclose(f);
}
// Fork addition: the keyboard layout (input switcher) flyout is placed by
// SetWindowPos_Hook rather than the DWM-cloak path above, so it gets its own
// line. anchor is "language" (the indicator) or "tray" (the island's tray, on
// taskbars without an indicator); originalX is where Windows put the flyout.
void LogInputSwitchPlacementToFileTai(PCWSTR monitorName,
                                      PCWSTR anchor,
                                      float anchorCenterXDip,
                                      UINT monitorDpi,
                                      int originalX,
                                      int x,
                                      int y,
                                      int cx,
                                      int cy) {
  std::lock_guard<std::mutex> lock(g_popupLogMutexTai);
  FILE* f = OpenPopupLogFileTai();
  if (!f) {
    return;
  }
  SYSTEMTIME st{};
  GetLocalTime(&st);
  POINT cursorPos{};
  GetCursorPos(&cursorPos);
  fwprintf(f,
           L"%02d:%02d:%02d.%03d InputSwitch monitor=%s monitorDpi=%u "
           L"anchor=%s anchorX=%.2f originalX=%d "
           L"setPos=(x=%d,y=%d,cx=%d,cy=%d) cursor=(%ld,%ld)\n",
           st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, monitorName,
           monitorDpi, anchor, anchorCenterXDip, originalX, x, y, cx, cy,
           cursorPos.x, cursorPos.y);
  fclose(f);
}
// Fork addition: the Notification Center is also placed through Explorer's
// GetViewPosition, the rect Explorer pushes to the flyout on every open, so
// that gets its own line too. viewRect is the rect Windows computed; placedX is
// where the hook moved its left edge. trayRight is the island tray's right edge
// in monitor-relative DIPs.
void LogNotificationCenterPlacementToFileTai(PCWSTR monitorName,
                                             UINT monitorDpi,
                                             int trayRightDip,
                                             RECT const& viewRect,
                                             int placedX) {
  std::lock_guard<std::mutex> lock(g_popupLogMutexTai);
  FILE* f = OpenPopupLogFileTai();
  if (!f) {
    return;
  }
  SYSTEMTIME st{};
  GetLocalTime(&st);
  POINT cursorPos{};
  GetCursorPos(&cursorPos);
  fwprintf(f,
           L"%02d:%02d:%02d.%03d NotificationCenter monitor=%s monitorDpi=%u "
           L"trayRight=%d viewRect=(x=%ld,y=%ld,cx=%ld,cy=%ld) placedX=%d "
           L"cursor=(%ld,%ld)\n",
           st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, monitorName,
           monitorDpi, trayRightDip, viewRect.left, viewRect.top,
           viewRect.right - viewRect.left, viewRect.bottom - viewRect.top,
           placedX, cursorPos.x, cursorPos.y);
  fclose(f);
}
// Fork addition: the taskbar's right-click menus. menu is TrayContextMenu or
// StartButtonContextMenu; edge is the island edge the menu is placed against
// (the tray's right, the start button's left). Stage "anchor" is the point the
// menu opens at: windows is Windows' point, placed the moved one. A tray menu
// then gets "moved" or "kept" once it has opened: windows is the top-left
// corner XAML gave it, placed where it ended up. All values are root-relative
// DIPs, which on a horizontal taskbar are monitor-relative.
void LogContextMenuPlacementToFileTai(PCWSTR menu,
                                      PCWSTR stage,
                                      PCWSTR monitorName,
                                      int edgeDip,
                                      float rootWidthDip,
                                      float marginDip,
                                      float menuWidthDip,
                                      float menuHeightDip,
                                      float windowsX,
                                      float windowsY,
                                      float placedX,
                                      float placedY) {
  std::lock_guard<std::mutex> lock(g_popupLogMutexTai);
  FILE* f = OpenPopupLogFileTai();
  if (!f) {
    return;
  }
  SYSTEMTIME st{};
  GetLocalTime(&st);
  POINT cursorPos{};
  GetCursorPos(&cursorPos);
  fwprintf(f,
           L"%02d:%02d:%02d.%03d %s %s monitor=%s edge=%d rootW=%.2f "
           L"margin=%.2f menu=%.2fx%.2f windows=(%.2f,%.2f) "
           L"placed=(%.2f,%.2f) cursor=(%ld,%ld)\n",
           st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, menu, stage,
           monitorName, edgeDip, rootWidthDip, marginDip, menuWidthDip,
           menuHeightDip, windowsX, windowsY, placedX, placedY, cursorPos.x,
           cursorPos.y);
  fclose(f);
}
// Fork addition: things the mod did to a taskbar window as a whole rather than
// to a flyout: event names what happened, detail the specifics.
void LogTaskbarEventToFileTai(PCWSTR event, PCWSTR detail) {
  std::lock_guard<std::mutex> lock(g_popupLogMutexTai);
  FILE* f = OpenPopupLogFileTai();
  if (!f) {
    return;
  }
  SYSTEMTIME st{};
  GetLocalTime(&st);
  fwprintf(f, L"%02d:%02d:%02d.%03d %s %s\n", st.wHour, st.wMinute,
           st.wSecond, st.wMilliseconds, event, detail);
  fclose(f);
}
// Fork addition: defined in win-dock-mod.cpp, called from the dependencies'
// HookSystemTraySymbols and HookTaskbarViewDllSymbolsStartButtonPosition.
bool HookTrayContextMenuPositionTai(HMODULE systemTrayModule);
bool HookStartButtonContextMenuPositionTai(HMODULE taskbarViewModule);
// Fork addition: defined in win-dock-mod.cpp, called from the dependencies'
// ApplySettingsFromTaskbarThread.
void RepairSecondaryTaskbarIslandTai(HWND taskbarWindow,
                                     std::wstring const& monitorName);
// Fork addition: defined in the start button position dependency, called from
// the taskbar icon size dependency's LoadLibraryExW_Hook. Both dependencies
// hooked LoadLibraryExW to catch Taskbar.View.dll loading, but a mod can hook
// a function only once, so the second hook was refused and the start button
// position's Taskbar.View.dll hooks were left out whenever Explorer started
// with the mod enabled. The first hook now passes the module on.
void HandleLoadedModuleIfTaskbarView(HMODULE module, LPCWSTR lpLibFileName);
// Fork addition: Windhawk caches the symbols a HookSymbols call finds, in one
// entry per module, and a call that misses rewrites the entry with its own
// symbols only. This mod hooks taskbar.dll, Taskbar.View.dll, SystemTray.dll
// and twinui.pcshell.dll from two or three places each, so the calls kept
// replacing each other's entries, and every Explorer start parsed those
// modules' symbol files again, partly on the taskbar thread. So each call also
// looks up the symbols that the earlier calls on its module asked for: the
// entry it writes then holds all of them, and from the next Explorer start on,
// each call finds its symbols there and leaves the entry as it is.
#ifndef WH_EDITING
static std::mutex g_symbolHooksByModuleMutexTai;
static std::unordered_map<HMODULE, std::vector<std::vector<std::wstring>>>
    g_symbolHooksByModuleTai;
#endif
// Fork addition: Windhawk looks the symbols up in its own cache, then online,
// and only then in the module's symbol file, which it downloads from
// Microsoft. Its online cache only has the mods from its catalog. When
// Microsoft published a Windows update's symbol files late, the catalog mods
// kept working, from symbols that Windhawk's symbol cache project ported from
// earlier builds of the updated modules, and this mod failed to load. The
// symbol-cache branch of this mod's repository holds those ported symbols for
// this mod's lookups (see tools/update-symbol-cache.py), and Windhawk is told
// to look there. A build missing from it, the usual case, is looked up in its
// symbol file as before.
static constexpr WCHAR kSymbolCacheUrlTai[] =
    L"https://raw.githubusercontent.com/vitaliiorlov/"
    L"windhawk-taskbar-centered-condensed/symbol-cache/taskbar-dock-like-vo/";
static constexpr WH_HOOK_SYMBOLS_OPTIONS kSymbolCacheOptionsTai = {
    .optionsSize = sizeof(WH_HOOK_SYMBOLS_OPTIONS),
    .onlineCacheUrl = kSymbolCacheUrlTai,
};
bool HookSymbolsTai(HMODULE module,
                    const WindhawkUtils::SYMBOL_HOOK* symbolHooks,
                    size_t symbolHooksCount) {
#ifdef WH_EDITING
  // The editor's view of the Windhawk API has no WH_SYMBOL_HOOK.
  return WindhawkUtils::HookSymbols(module, symbolHooks, symbolHooksCount,
                                    &kSymbolCacheOptionsTai);
#else
  // SYMBOL_HOOK keeps its fields private; WindhawkUtils::HookSymbols hands it
  // to Windhawk as the WH_SYMBOL_HOOK it mirrors.
  static_assert(sizeof(WindhawkUtils::SYMBOL_HOOK) == sizeof(WH_SYMBOL_HOOK));
  using SymbolName = std::remove_cvref_t<decltype(*WH_SYMBOL_HOOK{}.symbols)>;
  const auto* hooks = reinterpret_cast<const WH_SYMBOL_HOOK*>(symbolHooks);
  auto nameOf = [](const SymbolName& name) {
    return std::wstring_view(name.string, name.length);
  };
  std::vector<std::vector<std::wstring>> earlierHooks;
  {
    std::lock_guard<std::mutex> lock(g_symbolHooksByModuleMutexTai);
    auto& moduleHooks = g_symbolHooksByModuleTai[module];
    earlierHooks = moduleHooks;
    for (size_t i = 0; i < symbolHooksCount; i++) {
      std::vector<std::wstring> names;
      for (size_t j = 0; j < hooks[i].symbolsCount; j++) {
        names.emplace_back(nameOf(hooks[i].symbols[j]));
      }
      if (std::find(moduleHooks.begin(), moduleHooks.end(), names) ==
          moduleHooks.end()) {
        moduleHooks.push_back(std::move(names));
      }
    }
  }
  // A name this call asks for itself is left out of the look-ups, so that
  // Windhawk matches it to this call's hook.
  auto requested = [&](std::wstring_view name) {
    for (size_t i = 0; i < symbolHooksCount; i++) {
      for (size_t j = 0; j < hooks[i].symbolsCount; j++) {
        if (nameOf(hooks[i].symbols[j]) == name) {
          return true;
        }
      }
    }
    return false;
  };
  std::vector<std::vector<SymbolName>> lookupNames;
  for (const auto& names : earlierHooks) {
    std::vector<SymbolName> kept;
    for (const auto& name : names) {
      if (!requested(name)) {
        kept.push_back({name.c_str(), name.size()});
      }
    }
    if (!kept.empty()) {
      lookupNames.push_back(std::move(kept));
    }
  }
  std::vector<void*> lookupAddresses(lookupNames.size());
  std::vector<WH_SYMBOL_HOOK> allHooks(hooks, hooks + symbolHooksCount);
  for (size_t i = 0; i < lookupNames.size(); i++) {
    allHooks.push_back({lookupNames[i].data(), lookupNames[i].size(),
                        &lookupAddresses[i], nullptr, true});
  }
  return WindhawkUtils::HookSymbols(
      module,
      reinterpret_cast<const WindhawkUtils::SYMBOL_HOOK*>(allHooks.data()),
      allHooks.size(), &kSymbolCacheOptionsTai);
#endif
}
// Fork addition: hooking a module that loads after the mod normally takes
// milliseconds, since Windhawk finds its symbols in the cache. After a Windows
// update replaces the module, Windhawk first downloads its symbols from
// Microsoft, tens of MB for each of these, which took minutes after a large
// update. The hooks were set on the thread loading the module, mostly the
// taskbar's, so Explorer hung until the downloads finished, and restarting it
// started them over. So the hooks are set on a worker, and the loading thread
// waits for it only briefly: with the symbols cached, the module still runs
// hooked from the start; otherwise Explorer goes on without the hooks, and once
// the worker has set them, the taskbar is restyled as when the mod is enabled
// in a running Explorer. hookModule returns whether it found hooks to apply.
enum class ModuleHookStateTai { Running, Done, GivenUp };
struct ModuleHookWorkTai {
  std::function<bool()> hookModule;
  std::atomic<ModuleHookStateTai> state{ModuleHookStateTai::Running};
};
static std::mutex g_moduleHookWorkersMutexTai;
static std::vector<HANDLE> g_moduleHookWorkersTai;
static DWORD WINAPI ModuleHookWorkerTai(LPVOID parameter) {
  auto* work = static_cast<ModuleHookWorkTai*>(parameter);
  const bool hooked = work->hookModule();
  if (hooked) {
    Wh_ApplyHookOperations();
  }
  auto running = ModuleHookStateTai::Running;
  if (!work->state.compare_exchange_strong(running, ModuleHookStateTai::Done)) {
    // The loading thread has gone on, and the module ran without the hooks.
    if (hooked && !g_unloading) {
      Wh_Log(L"Module hooked once its symbols loaded; restyling the taskbar");
      ArmInitialExplorerStyleApplyDelay();
      ScheduleInitialExplorerStyleApply();
    }
    delete work;
  }
  return 0;
}
void RunModuleHooksTai(std::function<bool()> hookModule) {
  // Building a taskbar can wait here four times in a row (Taskbar.View.dll is
  // hooked by two dependencies), and Windows reports a window as not
  // responding after 5 s.
  constexpr DWORD kLoadingThreadWaitMs = 1000;
  auto* work = new ModuleHookWorkTai{std::move(hookModule)};
  HANDLE worker =
      CreateThread(nullptr, 0, ModuleHookWorkerTai, work, 0, nullptr);
  if (!worker) {
    Wh_Log(L"Failed to create a module hook worker: %lu", GetLastError());
    if (work->hookModule()) {
      Wh_ApplyHookOperations();
    }
    delete work;
    return;
  }
  if (WaitForSingleObject(worker, kLoadingThreadWaitMs) == WAIT_TIMEOUT) {
    auto running = ModuleHookStateTai::Running;
    if (work->state.compare_exchange_strong(running,
                                            ModuleHookStateTai::GivenUp)) {
      Wh_Log(L"Module symbols are still loading; hooking it in the background");
      std::lock_guard<std::mutex> lock(g_moduleHookWorkersMutexTai);
      g_moduleHookWorkersTai.push_back(worker);
      return;
    }
    // The worker has just finished, before the module ran.
    WaitForSingleObject(worker, INFINITE);
  }
  CloseHandle(worker);
  delete work;
}
// Wh_ModBeforeUninit and Wh_ModUninit: a worker still loading symbols would
// set its hooks during the unload, and it runs code from this DLL.
void JoinModuleHookWorkersTai() {
  std::vector<HANDLE> workers;
  {
    std::lock_guard<std::mutex> lock(g_moduleHookWorkersMutexTai);
    workers.swap(g_moduleHookWorkersTai);
  }
  for (HANDLE worker : workers) {
    WaitForSingleObject(worker, INFINITE);
    CloseHandle(worker);
  }
}
std::wstring GetMonitorName(HMONITOR monitor) {
    MONITORINFOEX monitorInfo = {};
    monitorInfo.cbSize = sizeof(MONITORINFOEX);
    if (monitor && GetMonitorInfo(monitor, &monitorInfo)) {
        return std::wstring(monitorInfo.szDevice);
    }
    return L"default";
}
std::wstring GetMonitorName(HWND hwnd) {
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    return GetMonitorName(monitor);
}
STDAPI GetDpiForMonitor
(HMONITOR hmonitor,
                        MONITOR_DPI_TYPE dpiType,
                        UINT* dpiX,
                        UINT* dpiY);
size_t OffsetFromAssemblyRegex(void* func,
                               size_t defValue,
                               std::regex regex,
                               int limit = 30) {
    BYTE* p = (BYTE*)func;
    for (int i = 0; i < limit; i++) {
        WH_DISASM_RESULT result;
        if (!Wh_Disasm(p, &result)) {
            break;
        }
        p += result.length;
        std::string_view s = result.text;
        if (s == "ret") {
            break;
        }
        std::match_results<std::string_view::const_iterator> match;
        if (std::regex_match(s.begin(), s.end(), match, regex)) {
            // Wh_Log(L"%S", result.text);
            return std::stoull(match[1], nullptr, 16);
        }
    }
    Wh_Log(L"Failed for %p", func);
    return defValue;
}
std::optional<bool> IsOsFeatureEnabled(UINT32 featureId) {
    enum FEATURE_ENABLED_STATE {
        FEATURE_ENABLED_STATE_DEFAULT = 0,
        FEATURE_ENABLED_STATE_DISABLED = 1,
        FEATURE_ENABLED_STATE_ENABLED = 2,
    };
#pragma pack(push, 1)
    struct RTL_FEATURE_CONFIGURATION {
        unsigned int featureId;
        unsigned __int32 group : 4;
        FEATURE_ENABLED_STATE enabledState : 2;
        unsigned __int32 enabledStateOptions : 1;
        unsigned __int32 unused1 : 1;
        unsigned __int32 variant : 6;
        unsigned __int32 variantPayloadKind : 2;
        unsigned __int32 unused2 : 16;
        unsigned int payload;
    };
#pragma pack(pop)
    using RtlQueryFeatureConfiguration_t =
        int(NTAPI*)(UINT32, int, INT64*, RTL_FEATURE_CONFIGURATION*);
    static RtlQueryFeatureConfiguration_t pRtlQueryFeatureConfiguration = []() {
        HMODULE hNtDll = GetModuleHandle(L"ntdll.dll");
        return hNtDll ? (RtlQueryFeatureConfiguration_t)GetProcAddress(
                            hNtDll, "RtlQueryFeatureConfiguration")
                      : nullptr;
    }();
    if (!pRtlQueryFeatureConfiguration) {
        Wh_Log(L"RtlQueryFeatureConfiguration not found");
        return std::nullopt;
    }
    RTL_FEATURE_CONFIGURATION feature = {0};
    INT64 changeStamp = 0;
    HRESULT hr =
        pRtlQueryFeatureConfiguration(featureId, 1, &changeStamp, &feature);
    if (SUCCEEDED(hr)) {
        Wh_Log(L"RtlQueryFeatureConfiguration result for %u: %d", featureId,
               feature.enabledState);
        switch (feature.enabledState) {
            case FEATURE_ENABLED_STATE_DISABLED:
                return false;
            case FEATURE_ENABLED_STATE_ENABLED:
                return true;
            case FEATURE_ENABLED_STATE_DEFAULT:
                return std::nullopt;
        }
    } else {
        Wh_Log(L"RtlQueryFeatureConfiguration error for %u: %08X", featureId,
               hr);
    }
    return std::nullopt;
}
FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }
        if (enumCallback(child)) {
            return child;
        }
    }
    return nullptr;
}
FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}
FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}
bool IsVerticalTaskbar() {
    APPBARDATA appBarData = {
        .cbSize = sizeof(APPBARDATA),
    };
    if (!SHAppBarMessage(ABM_GETTASKBARPOS, &appBarData)) {
        Wh_Log(L"SHAppBarMessage(ABM_GETTASKBARPOS) failed");
        return false;
    }
    return appBarData.uEdge == ABE_LEFT || appBarData.uEdge == ABE_RIGHT;
}
void OverrideResourceDirectoryLookup(
    PCSTR sourceFunctionName,
    const winrt::Windows::Foundation::IInspectable* key,
    winrt::Windows::Foundation::IInspectable* value) {
    if (g_unloading || !key || !value) {
        return;
    }
    const auto keyString = key->try_as<winrt::hstring>();
    if (!keyString) {
        return;
    }
    double newValueDouble;
    if (*keyString == L"MediumTaskbarButtonExtent") {
        newValueDouble = g_settings_tbiconsize.taskbarButtonWidth;
    } else if (*keyString == L"SmallTaskbarButtonExtent") {
        newValueDouble = g_settings_tbiconsize.taskbarButtonWidthSmall;
    } else {
        return;
    }
    const auto valueDouble = value->try_as<double>();
    if (!valueDouble) {
        return;
    }
    if (newValueDouble != *valueDouble) {
        Wh_Log(L"[%S] Overriding value %s: %f->%f", sourceFunctionName,
               keyString->c_str(), *valueDouble, newValueDouble);
        *value = winrt::box_value(newValueDouble);
    }
}
using ResourceDictionary_Lookup_TaskbarView_t =
    winrt::Windows::Foundation::IInspectable*(
        WINAPI*)(void* pThis,
                 void** result,
                 winrt::Windows::Foundation::IInspectable* key);
ResourceDictionary_Lookup_TaskbarView_t
    ResourceDictionary_Lookup_TaskbarView_Original;
winrt::Windows::Foundation::IInspectable* WINAPI
ResourceDictionary_Lookup_TaskbarView_Hook(
    void* pThis,
    void** result,
    winrt::Windows::Foundation::IInspectable* key) {
    //
    auto ret = ResourceDictionary_Lookup_TaskbarView_Original
        ? ResourceDictionary_Lookup_TaskbarView_Original(pThis, result, key)
        : nullptr;
    if (!ret || !*ret) {
        return ret;
    }
    OverrideResourceDirectoryLookup(__FUNCTION__, key, ret);
    return ret;
}
using ResourceDictionary_Lookup_SearchUxUi_t =
    winrt::Windows::Foundation::IInspectable*(
        WINAPI*)(void* pThis,
                 void** result,
                 winrt::Windows::Foundation::IInspectable* key);
ResourceDictionary_Lookup_SearchUxUi_t
    ResourceDictionary_Lookup_SearchUxUi_Original;
winrt::Windows::Foundation::IInspectable* WINAPI
ResourceDictionary_Lookup_SearchUxUi_Hook(
    void* pThis,
    void** result,
    winrt::Windows::Foundation::IInspectable* key) {
    //
    auto ret = ResourceDictionary_Lookup_SearchUxUi_Original
        ? ResourceDictionary_Lookup_SearchUxUi_Original(pThis, result, key)
        : nullptr;
    if (!ret || !*ret) {
        return ret;
    }
    OverrideResourceDirectoryLookup(__FUNCTION__, key, ret);
    return ret;
}
using IconUtils_GetIconSize_t = void(WINAPI*)(bool isSmall,
                                              int type,
                                              SIZE* size);
IconUtils_GetIconSize_t IconUtils_GetIconSize_Original;
void WINAPI IconUtils_GetIconSize_Hook(bool isSmall, int type, SIZE* size) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();
    if (g_hasDynamicIconScaling) {
        IconUtils_GetIconSize_Original(isSmall, type, size);
        return;
    }
    IconUtils_GetIconSize_Original(isSmall, type, size);
    if (!g_unloading && !isSmall) {
        size->cx = MulDiv(size->cx, g_settings_tbiconsize.iconSize, 24);
        size->cy = MulDiv(size->cy, g_settings_tbiconsize.iconSize, 24);
    }
}
using IconContainer_IsStorageRecreationRequired_t = bool(WINAPI*)(void* pThis,
                                                                  void* param1,
                                                                  int flags);
IconContainer_IsStorageRecreationRequired_t
    IconContainer_IsStorageRecreationRequired_Original;
bool WINAPI IconContainer_IsStorageRecreationRequired_Hook(void* pThis,
                                                           void* param1,
                                                           int flags) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();
    if (g_hasDynamicIconScaling) {
        return IconContainer_IsStorageRecreationRequired_Original(pThis, param1,
                                                                  flags);
    }
    if (g_applyingSettings) {
        return true;
    }
    return IconContainer_IsStorageRecreationRequired_Original(pThis, param1,
                                                              flags);
}
using TrayUI_GetMinSize_t = void(WINAPI*)(void* pThis,
                                          HMONITOR monitor,
                                          SIZE* size);
TrayUI_GetMinSize_t TrayUI_GetMinSize_Original;
void WINAPI TrayUI_GetMinSize_Hook(void* pThis, HMONITOR monitor, SIZE* size) {
    TrayUI_GetMinSize_Original(pThis, monitor, size);
    // Reassign min height to fix displaced secondary taskbar when auto-hide is
    // enabled.
    if (!IsVerticalTaskbar() && g_taskbarHeight) {
        UINT dpiX = 0;
        UINT dpiY = 0;
        GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);
        size->cy = MulDiv(g_taskbarHeight, dpiY, 96);
    }
}
using CIconLoadingFunctions_GetClassLongPtrW_t = ULONG_PTR(WINAPI*)(void* pThis,
                                                                    HWND hWnd,
                                                                    int nIndex);
CIconLoadingFunctions_GetClassLongPtrW_t
    CIconLoadingFunctions_GetClassLongPtrW_Original;
ULONG_PTR WINAPI CIconLoadingFunctions_GetClassLongPtrW_Hook(void* pThis,
                                                             HWND hWnd,
                                                             int nIndex) {
    Wh_Log(L"> hasDynamicIconScaling=%d, nIndex=%d", g_hasDynamicIconScaling,
           nIndex);
    if (g_hasDynamicIconScaling) {
        return CIconLoadingFunctions_GetClassLongPtrW_Original(pThis, hWnd,
                                                               nIndex);
    }
    if (!g_unloading && nIndex == GCLP_HICON && g_settings_tbiconsize.iconSize <= 16) {
        nIndex = GCLP_HICONSM;
    }
    ULONG_PTR ret =
        CIconLoadingFunctions_GetClassLongPtrW_Original(pThis, hWnd, nIndex);
    return ret;
}
using CIconLoadingFunctions_SendMessageCallbackW_t =
    BOOL(WINAPI*)(void* pThis,
                  HWND hWnd,
                  UINT Msg,
                  WPARAM wParam,
                  LPARAM lParam,
                  SENDASYNCPROC lpResultCallBack,
                  ULONG_PTR dwData);
CIconLoadingFunctions_SendMessageCallbackW_t
    CIconLoadingFunctions_SendMessageCallbackW_Original;
BOOL WINAPI
CIconLoadingFunctions_SendMessageCallbackW_Hook(void* pThis,
                                                HWND hWnd,
                                                UINT Msg,
                                                WPARAM wParam,
                                                LPARAM lParam,
                                                SENDASYNCPROC lpResultCallBack,
                                                ULONG_PTR dwData) {
    Wh_Log(L"> hasDynamicIconScaling=%d, Msg=%u, wParam=%zu, lParam=%zu",
           g_hasDynamicIconScaling, Msg, wParam, lParam);
    if (g_hasDynamicIconScaling) {
        return CIconLoadingFunctions_SendMessageCallbackW_Original(
            pThis, hWnd, Msg, wParam, lParam, lpResultCallBack, dwData);
    }
    if (!g_unloading && Msg == WM_GETICON && wParam == ICON_BIG &&
        g_settings_tbiconsize.iconSize <= 16) {
        wParam = ICON_SMALL2;
    }
    BOOL ret = CIconLoadingFunctions_SendMessageCallbackW_Original(
        pThis, hWnd, Msg, wParam, lParam, lpResultCallBack, dwData);
    return ret;
}
using ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_t =
    void(WINAPI*)(void* pThis);
ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_t
    ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original;
void WINAPI ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);
    if (g_hasDynamicIconScaling) {
        ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original(pThis);
        return;
    }
    g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId =
        GetCurrentThreadId();
    ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original(pThis);
    g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId = 0;
}
using TrayUI__StuckTrayChange_t = void(WINAPI*)(void* pThis);
TrayUI__StuckTrayChange_t TrayUI__StuckTrayChange_Original;
using TrayUI__HandleSettingChange_t = void(WINAPI*)(void* pThis,
                                                    void* param1,
                                                    void* param2,
                                                    void* param3,
                                                    void* param4);
TrayUI__HandleSettingChange_t TrayUI__HandleSettingChange_Original;
void WINAPI TrayUI__HandleSettingChange_Hook(void* pThis,
                                             void* param1,
                                             void* param2,
                                             void* param3,
                                             void* param4) {
    TrayUI__HandleSettingChange_Original(pThis, param1, param2, param3, param4);
    if (g_applyingSettings) {
        TrayUI__StuckTrayChange_Original(pThis);
    }
}
using TaskListItemViewModel_GetIconHeight_t = int(WINAPI*)(void* pThis,
                                                           void* param1,
                                                           double* iconHeight);
TaskListItemViewModel_GetIconHeight_t
    TaskListItemViewModel_GetIconHeight_Original;
int WINAPI TaskListItemViewModel_GetIconHeight_Hook(void* pThis,
                                                    void* param1,
                                                    double* iconHeight) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();
    if (g_hasDynamicIconScaling) {
        return TaskListItemViewModel_GetIconHeight_Original(pThis, param1,
                                                            iconHeight);
    }
    int ret =
        TaskListItemViewModel_GetIconHeight_Original(pThis, param1, iconHeight);
    if (!g_unloading) {
        *iconHeight = g_settings_tbiconsize.iconSize;
    }
    return ret;
}
using TaskListGroupViewModel_GetIconHeight_t = int(WINAPI*)(void* pThis,
                                                            void* param1,
                                                            double* iconHeight);
TaskListGroupViewModel_GetIconHeight_t
    TaskListGroupViewModel_GetIconHeight_Original;
int WINAPI TaskListGroupViewModel_GetIconHeight_Hook(void* pThis,
                                                     void* param1,
                                                     double* iconHeight) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);
    if (g_hasDynamicIconScaling) {
        return TaskListGroupViewModel_GetIconHeight_Original(pThis, param1,
                                                             iconHeight);
    }
    int ret = TaskListGroupViewModel_GetIconHeight_Original(pThis, param1,
                                                            iconHeight);
    if (!g_unloading) {
        *iconHeight = g_settings_tbiconsize.iconSize;
    }
    return ret;
}
using TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_t =
    double(WINAPI*)(int enumTaskbarSize);
TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_t
    TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Original;
double WINAPI
TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Hook(
    int enumTaskbarSize) {
    Wh_Log(L"> hasDynamicIconScaling=%d, enumTaskbarSize=%d",
           g_hasDynamicIconScaling, enumTaskbarSize);
    // Even if the feature flag is enabled, the feature may not be actually
    // enabled for some reason. Handle this here by resetting the flag.
    if (g_hasDynamicIconScaling) {
        Wh_Log(L"Setting hasDynamicIconScaling to false");
        g_hasDynamicIconScaling = false;
    }
    if (!g_unloading && (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        return g_settings_tbiconsize.iconSize ;
    }
    return TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Original(
        enumTaskbarSize);
}
using TaskbarConfiguration_GetIconHeightInViewPixels_double_t =
    double(WINAPI*)(double baseHeight);
TaskbarConfiguration_GetIconHeightInViewPixels_double_t
    TaskbarConfiguration_GetIconHeightInViewPixels_double_Original;
double WINAPI
TaskbarConfiguration_GetIconHeightInViewPixels_double_Hook(double baseHeight) {
    Wh_Log(L"> hasDynamicIconScaling=%d, baseHeight=%f",
           g_hasDynamicIconScaling, baseHeight);
    // Even if the feature flag is enabled, the feature may not be actually
    // enabled for some reason. Handle this here by resetting the flag.
    if (g_hasDynamicIconScaling) {
        Wh_Log(L"Setting hasDynamicIconScaling to false");
        g_hasDynamicIconScaling = false;
    }
    if (!g_unloading) {
        return g_settings_tbiconsize.iconSize;
    }
    return TaskbarConfiguration_GetIconHeightInViewPixels_double_Original(
        baseHeight);
}
// TaskbarFrame::GetMetrics uses the icon height only to pick a posture button
// extent, so it gets the stock height, which also tells the GetMetrics hook
// which extent was picked.
thread_local bool g_inTaskbarFrame_GetMetrics;
thread_local std::optional<double> g_TaskbarFrame_GetMetrics_iconHeight;
using TaskbarConfiguration_GetIconHeightInViewPixels_method_t =
    double(WINAPI*)(void* pThis);
TaskbarConfiguration_GetIconHeightInViewPixels_method_t
    TaskbarConfiguration_GetIconHeightInViewPixels_method_Original;
double WINAPI
TaskbarConfiguration_GetIconHeightInViewPixels_method_Hook(void* pThis) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();
    double iconSize =
        TaskbarConfiguration_GetIconHeightInViewPixels_method_Original(pThis);
    // Stock heights tell the postures apart: 16 small, 24 medium, 32 tablet.
    // The customized heights can't, they may be equal.
    g_smallIconSize = iconSize <= 16;
    if (g_inTaskbarFrame_GetMetrics) {
        g_TaskbarFrame_GetMetrics_iconHeight = iconSize;
        return iconSize;
    }
    if (!g_unloading) {
        return iconSize <= 16 ? g_settings_tbiconsize.iconSizeSmall : g_settings_tbiconsize.iconSize;
    }
    return iconSize;
}
using TaskListButton_IconHeight_t = void(WINAPI*)(void* pThis, double height);
TaskListButton_IconHeight_t TaskListButton_IconHeight_Original;
size_t GetIconHeightOffset() {
    static size_t iconHeightOffset = []() -> size_t {
        if (!TaskListButton_IconHeight_Original) {
            Wh_Log(L"Error: TaskListButton_IconHeight_Original is null");
            return 0;
        }
        size_t offset =
#if defined(_M_X64)
            OffsetFromAssemblyRegex(
                (void*)TaskListButton_IconHeight_Original, 0,
                std::regex(R"(movsd xmm\d+, qword ptr \[rcx\+0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#elif defined(_M_ARM64)
            OffsetFromAssemblyRegex(
                (void*)TaskListButton_IconHeight_Original, 0,
                std::regex(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#else
#error "Unsupported architecture"
#endif
        Wh_Log(L"iconHeightOffset=0x%X", offset);
        return offset > 0xFFFF ? 0 : offset;
    }();
    return iconHeightOffset;
}
void TaskListButton_IconHeight_InitOffsets() {
    GetIconHeightOffset();
}
// A property accessor of a C++/WinRT interface is a generic "use a fixed vtable
// slot" thunk, which the linker folds with the identical accessors of unrelated
// interfaces, so a hook on one of them is called for all of them and has to
// confirm what it was called on. pThis is a C++/WinRT wrapper, so it points at
// the ABI interface pointer, and WinRT interfaces are IInspectable derived.
bool IsRuntimeClass(void* pThis, std::wstring_view className) {
    void* abi = pThis ? *(void**)pThis : nullptr;
    if (!abi) {
        return false;
    }
    // Keyed by vtable, so the class name is queried once per interface.
    static std::mutex mutex;
    static std::unordered_map<void*, winrt::hstring> cache;
    std::lock_guard<std::mutex> guard(mutex);
    auto [it, inserted] = cache.try_emplace(*(void**)abi);
    if (inserted) {
        try {
            it->second = winrt::get_class_name(
                *reinterpret_cast<winrt::Windows::Foundation::IInspectable*>(
                    pThis));
            Wh_Log(L"%s", it->second.c_str());
        } catch (const winrt::hresult_error& ex) {
            Wh_Log(L"Error %08X: %s", ex.code().value, ex.message().c_str());
        }
    }
    return it->second == className;
}
// Newer C++/WinRT versions call property setters through consume_general, which
// is passed the ABI method as a pointer to a member function, i.e. a thunk
// which loads the method from the vtable. Returns the thunk's vtable offset.
size_t GetVcallThunkVtableOffset(void* thunk) {
#if defined(_M_X64)
    // mov rax, [rcx]
    // mov rax, [rax+0x90]
    static const std::regex regex(R"(mov \w+, \[\w+\+0x([0-9a-f]+)\])",
                                  std::regex_constants::icase);
#elif defined(_M_ARM64)
    // ldr x16, [x0]
    // ldr x16, [x16, #0x90]
    static const std::regex regex(R"(ldr\s+x\d+, \[x\d+, #0x([0-9a-f]+)\])",
                                  std::regex_constants::icase);
#else
#error "Unsupported architecture"
#endif
    return OffsetFromAssemblyRegex(thunk, 0, regex, 2);
}
// IFrameworkElement vtable offsets, past the 6 IInspectable methods.
constexpr size_t kFrameworkElementPutWidthOffset = (6 + 10) * sizeof(void*);
constexpr size_t kFrameworkElementPutHeightOffset = (6 + 12) * sizeof(void*);
using FrameworkElement_SetDouble_t = void(WINAPI*)(void* pThis,
                                                   void* method,
                                                   double* value);
// enumTaskbarSize is a winrt::WindowsUdk::UI::Shell::TaskbarSize: 0 small, 1
// regular, 2 large. The mod isn't compatible with the small size, so the
// taskbar is made to see the regular size instead.
int OverrideTaskbarSettingsSize(PCSTR sourceFunctionName,
                                void* pThis,
                                int enumTaskbarSize) {
    // The getter is folded with the ones of unrelated interfaces, such as
    // TaskListGroupViewModel::ViewModelCount and Badge::Glyph.
    if (g_unloading || enumTaskbarSize != 0 ||
        !IsRuntimeClass(pThis, L"WindowsUdk.UI.Shell.TaskbarSettings")) {
        return enumTaskbarSize;
    }
    Wh_Log(L"[%S] Overriding the small taskbar size", sourceFunctionName);
    return 1;
}
using TaskbarSettings_Size_t = int(WINAPI*)(void* pThis);
TaskbarSettings_Size_t TaskbarSettings_Size_TaskbarDll_Original;
int WINAPI TaskbarSettings_Size_TaskbarDll_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(
        __FUNCTION__, pThis, TaskbarSettings_Size_TaskbarDll_Original(pThis));
}
TaskbarSettings_Size_t TaskbarSettings_Size_SystemTray_Original;
int WINAPI TaskbarSettings_Size_SystemTray_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(
        __FUNCTION__, pThis, TaskbarSettings_Size_SystemTray_Original(pThis));
}
TaskbarSettings_Size_t TaskbarSettings_Size_TaskbarView_Original;
int WINAPI TaskbarSettings_Size_TaskbarView_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(
        __FUNCTION__, pThis, TaskbarSettings_Size_TaskbarView_Original(pThis));
}
using SystemTrayController_GetFrameSize_t =
    double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTrayController_GetFrameSize_t SystemTrayController_GetFrameSize_Original;
double WINAPI SystemTrayController_GetFrameSize_Hook(void* pThis,
                                                     int enumTaskbarSize) {
    Wh_Log(L"> %d", enumTaskbarSize);
    if (!IsVerticalTaskbar() && g_taskbarHeight &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        return g_taskbarHeight;
    }
    return SystemTrayController_GetFrameSize_Original(pThis, enumTaskbarSize);
}
using SystemTraySecondaryController_GetFrameSize_t =
    double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTraySecondaryController_GetFrameSize_t
    SystemTraySecondaryController_GetFrameSize_Original;
double WINAPI
SystemTraySecondaryController_GetFrameSize_Hook(void* pThis,
                                                int enumTaskbarSize) {
    Wh_Log(L"> %d", enumTaskbarSize);
    if (!IsVerticalTaskbar() && g_taskbarHeight &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        return g_taskbarHeight;
    }
    return SystemTraySecondaryController_GetFrameSize_Original(pThis,
                                                               enumTaskbarSize);
}
using TaskbarConfiguration_GetFrameSize_t =
    double(WINAPI*)(int enumTaskbarSize);
TaskbarConfiguration_GetFrameSize_t TaskbarConfiguration_GetFrameSize_Original;
double WINAPI TaskbarConfiguration_GetFrameSize_Hook(int enumTaskbarSize) {
    Wh_Log(L"> %d", enumTaskbarSize);
    if (!g_originalTaskbarHeight &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        g_originalTaskbarHeight =
            TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
    }
    if (!IsVerticalTaskbar() && g_taskbarHeight &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        return g_taskbarHeight;
    }
    return TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
}
#ifdef _M_ARM64
thread_local double* g_TaskbarConfiguration_UpdateFrameSize_frameSize;
using TaskbarConfiguration_UpdateFrameSize_t = void(WINAPI*)(void* pThis);
TaskbarConfiguration_UpdateFrameSize_t
    TaskbarConfiguration_UpdateFrameSize_SymbolAddress;
LONG GetFrameSizeOffset() {
    static LONG frameSizeOffset = []() -> LONG {
        if (!TaskbarConfiguration_UpdateFrameSize_SymbolAddress) {
            Wh_Log(
                L"Error: TaskbarConfiguration_UpdateFrameSize_SymbolAddress is "
                L"null");
            return 0;
        }
        // Find the offset to the frame size.
        // str d16, [x19, #0x50]
        const DWORD* start =
            (const DWORD*)TaskbarConfiguration_UpdateFrameSize_SymbolAddress;
        const DWORD* end = start + 0x80;
        std::regex regex1(R"(str\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }
            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }
            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }
            // Wh_Log(L"%S", result1.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"frameSizeOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
        Wh_Log(L"frameSizeOffset not found");
        return 0;
    }();
    return frameSizeOffset;
}
void TaskbarConfiguration_UpdateFrameSize_InitOffsets() {
    GetFrameSizeOffset();
}
TaskbarConfiguration_UpdateFrameSize_t
    TaskbarConfiguration_UpdateFrameSize_Original;
void WINAPI TaskbarConfiguration_UpdateFrameSize_Hook(void* pThis) {
    LONG frameSizeOffset = GetFrameSizeOffset();
    if (!frameSizeOffset) {
        Wh_Log(L"Error: frameSizeOffset is invalid");
        TaskbarConfiguration_UpdateFrameSize_Original(pThis);
        return;
    }
    g_TaskbarConfiguration_UpdateFrameSize_frameSize =
        (double*)((BYTE*)pThis + frameSizeOffset);
    TaskbarConfiguration_UpdateFrameSize_Original(pThis);
    g_TaskbarConfiguration_UpdateFrameSize_frameSize = nullptr;
}
using Event_operator_call_t = void(WINAPI*)(void* pThis);
Event_operator_call_t Event_operator_call_Original;
void WINAPI Event_operator_call_Hook(void* pThis) {
    if (g_TaskbarConfiguration_UpdateFrameSize_frameSize) {
        if (!g_originalTaskbarHeight) {
            g_originalTaskbarHeight =
                *g_TaskbarConfiguration_UpdateFrameSize_frameSize;
        }
        if (!IsVerticalTaskbar() && g_taskbarHeight) {
            *g_TaskbarConfiguration_UpdateFrameSize_frameSize = g_taskbarHeight;
        }
    }
    Event_operator_call_Original(pThis);
}
#endif  // _M_ARM64
using SystemTrayController_UpdateFrameSize_t = void(WINAPI*)(void* pThis);
SystemTrayController_UpdateFrameSize_t
    SystemTrayController_UpdateFrameSize_SymbolAddress;
LONG GetLastHeightOffset() {
    static LONG lastHeightOffset = []() -> LONG {
        if (!SystemTrayController_UpdateFrameSize_SymbolAddress) {
            Wh_Log(
                L"Error: SystemTrayController_UpdateFrameSize_SymbolAddress is "
                L"null");
            return 0;
        }
        // Find the last height offset to reset the height value.
#if defined(_M_X64)
        // 66 0f 2e b3 b0 00 00 00 UCOMISD    uVar4,qword ptr [RBX + 0xb0]
        // 7a 4c                   JP         LAB_180075641
        // 75 4a                   JNZ        LAB_180075641
        //
        // Newer insider builds (first seen in 2126.5501.20.6000):
        // 660f2e87b0000000 ucomisd xmm0, mmword ptr [rdi+0B0h]
        // 7a02             jp      18006c931
        // 7410             je      18006c941
        //
        // Newer insider builds (first seen in 2604.8002.400.0):
        // 66 0f 2e b7 b0 00 00 00   UCOMISD    XMM6,qword ptr [RDI + 0xb0]
        // 7a 06                     JP         LAB_1800828e3
        // 0f 84 84 00 00 00         JZ         LAB_180082967
        const BYTE* start =
            (const BYTE*)SystemTrayController_UpdateFrameSize_SymbolAddress;
        const BYTE* end = start + 0x400;
        for (const BYTE* p = start; p != end; p++) {
            if (p[0] == 0x66 && p[1] == 0x0F && p[2] == 0x2E &&
                (p[3] & 0xC0) == 0x80 && p[8] == 0x7A &&
                (p[10] == 0x74 || p[10] == 0x75 ||
                 (p[10] == 0x0F && (p[11] == 0x84 || p[11] == 0x85)))) {
                LONG offset = *(LONG*)(p + 4);
                Wh_Log(L"lastHeightOffset=0x%X", offset);
                return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
            }
        }
#elif defined(_M_ARM64)
        // fd405a70 ldr  d16,[x19,#0xB0]
        // 1e702000 fcmp d0,d16
        // 54000080 beq  [...]::UpdateFrameSize+0x6c
        const DWORD* start =
            (const DWORD*)SystemTrayController_UpdateFrameSize_SymbolAddress;
        const DWORD* end = start + 0x100;
        std::regex regex1(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])");
        std::regex regex2(R"(fcmp\s+d\d+, d\d+)");
        std::regex regex3(R"(b\.eq\s+0x[0-9a-f]+)");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }
            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }
            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }
            WH_DISASM_RESULT result2;
            if (!Wh_Disasm((void*)(p + 1), &result2)) {
                break;
            }
            std::string_view s2 = result2.text;
            if (!std::regex_match(s2.begin(), s2.end(), regex2)) {
                continue;
            }
            WH_DISASM_RESULT result3;
            if (!Wh_Disasm((void*)(p + 2), &result3)) {
                break;
            }
            std::string_view s3 = result3.text;
            if (!std::regex_match(s3.begin(), s3.end(), regex3)) {
                continue;
            }
            // Wh_Log(L"%S", result1.text);
            // Wh_Log(L"%S", result2.text);
            // Wh_Log(L"%S", result3.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"lastHeightOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#else
#error "Unsupported architecture"
#endif
        Wh_Log(L"lastHeightOffset not found");
        return 0;
    }();
    return lastHeightOffset;
}
void SystemTrayController_UpdateFrameSize_InitOffsets() {
    GetLastHeightOffset();
}
SystemTrayController_UpdateFrameSize_t
    SystemTrayController_UpdateFrameSize_Original;
void WINAPI SystemTrayController_UpdateFrameSize_Hook(void* pThis) {
    if (IsVerticalTaskbar()) {
        SystemTrayController_UpdateFrameSize_Original(pThis);
        return;
    }
    LONG lastHeightOffset = GetLastHeightOffset();
    if (lastHeightOffset) {
        *(double*)((BYTE*)pThis + lastHeightOffset) = 0;
    } else {
        Wh_Log(L"Error: lastHeightOffset is invalid");
    }
    g_inSystemTrayController_UpdateFrameSize = true;
    SystemTrayController_UpdateFrameSize_Original(pThis);
    g_inSystemTrayController_UpdateFrameSize = false;
ApplySettingsFromTaskbarThreadGeometryChanged();
}
using TaskbarFrame_MaxHeight_double_t = void(WINAPI*)(void* pThis,
                                                      double value);
TaskbarFrame_MaxHeight_double_t TaskbarFrame_MaxHeight_double_Original;
using TaskbarFrame_Height_double_t = void(WINAPI*)(void* pThis, double value);
TaskbarFrame_Height_double_t TaskbarFrame_Height_double_Original;
void WINAPI TaskbarFrame_Height_double_Hook(void* pThis, double value) {
    if (IsVerticalTaskbar()) {
        TaskbarFrame_Height_double_Original(pThis, value);
        return;
    }
    if (TaskbarFrame_MaxHeight_double_Original) {
        TaskbarFrame_MaxHeight_double_Original(
            pThis, std::numeric_limits<double>::infinity());
    }
    return TaskbarFrame_Height_double_Original(pThis, value);
}
void* TaskbarController_OnGroupingModeChanged_Original;
LONG GetTaskbarFrameOffset() {
    static LONG taskbarFrameOffset = []() -> LONG {
        if (!TaskbarController_OnGroupingModeChanged_Original) {
            Wh_Log(
                L"Error: TaskbarController_OnGroupingModeChanged_Original is "
                L"null");
            return 0;
        }
#if defined(_M_X64)
        // 48:83EC 28               | sub rsp,28
        // 48:8B81 88020000         | mov rax,qword ptr ds:[rcx+288]
        // or
        // 4C:8B81 80020000         | mov r8,qword ptr ds:[rcx+280]
        const BYTE* p =
            (const BYTE*)TaskbarController_OnGroupingModeChanged_Original;
        if (p && p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xEC &&
            (p[4] == 0x48 || p[4] == 0x4C) && p[5] == 0x8B &&
            (p[6] & 0xC0) == 0x80) {
            LONG offset = *(LONG*)(p + 7);
            Wh_Log(L"taskbarFrameOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#elif defined(_M_ARM64)
        // 00000001`806b1810 a9bf7bfd stp fp,lr,[sp,#-0x10]!
        // 00000001`806b1814 910003fd mov fp,sp
        // 00000001`806b1818 aa0003e8 mov x8,x0
        // 00000001`806b181c f9414500 ldr x0,[x8,#0x288]
        const DWORD* start =
            (const DWORD*)TaskbarController_OnGroupingModeChanged_Original;
        const DWORD* end = start + 10;
        std::regex regex1(R"(ldr\s+x\d+, \[x\d+, #0x([0-9a-f]+)\])");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }
            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }
            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }
            // Wh_Log(L"%S", result1.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"taskbarFrameOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#else
#error "Unsupported architecture"
#endif
        Wh_Log(L"taskbarFrameOffset not found");
        return 0;
    }();
    return taskbarFrameOffset;
}
void TaskbarController_OnGroupingModeChanged_InitOffsets() {
    GetTaskbarFrameOffset();
}
// With custom scaling, the DPI is the scaling percentage rounded to a whole DPI
// value, e.g. 106 for 110%. The taskbar window height is scaled by the DPI, but
// XAML scales by the exact percentage, and when the two round to a different
// pixel count, the frame leaves a gap below it or gets cut off. Returns the
// height which XAML scales to the window height.
double GetFrameHeightMatchingWindow(FrameworkElement frameElement, int height) {
    auto xamlRoot = frameElement.XamlRoot();
    if (!xamlRoot) {
        return height;
    }
    double scale = xamlRoot.RasterizationScale();
    int dpi = static_cast<int>(std::lround(scale * 96));
    int windowHeight = MulDiv(height, dpi, 96);
    if (std::floor(height * scale + 0.5) == windowHeight) {
        return height;
    }
    return windowHeight / scale;
}
bool ApplyFrameHeightMatchingWindow(FrameworkElement frameElement) {
    int taskbarHeight = g_taskbarHeight;
    if (g_unloading || !taskbarHeight ||
        frameElement.Height() != taskbarHeight) {
        return false;
    }
    double height = GetFrameHeightMatchingWindow(frameElement, taskbarHeight);
    if (height == taskbarHeight || IsVerticalTaskbar()) {
        return false;
    }
    Wh_Log(L"Adjusting frame height for the XAML scale: %d->%f", taskbarHeight,
           height);
    frameElement.Height(height);
    return true;
}
void UpdateTaskbarFrameContentGridHeight(FrameworkElement taskbarFrameElement) {
    auto contentGrid = Media::VisualTreeHelper::GetParent(taskbarFrameElement)
                           .try_as<FrameworkElement>();
    if (contentGrid) {
        double height = taskbarFrameElement.Height();
        double contentGridHeight = contentGrid.Height();
        if (contentGridHeight > 0 && contentGridHeight != height) {
            Wh_Log(L"Adjusting contentGrid.Height: %f->%f", contentGridHeight,
                   height);
            contentGrid.Height(height);
        }
    }
}
using TaskbarController_OnGroupingModeChanged_t = void(WINAPI*)(void* pThis);
TaskbarController_OnGroupingModeChanged_t
    TaskbarController_OnGroupingModeChanged_Hook_Original;
void WINAPI TaskbarController_OnGroupingModeChanged_Hook(void* pThis) {
    Wh_Log(L"TaskbarController::OnGroupingModeChanged Hook");
    TaskbarController_OnGroupingModeChanged_Hook_Original(pThis);
    ApplySettingsFromTaskbarThreadGeometryChanged();
}
using TaskbarController_UpdateFrameHeight_t = void(WINAPI*)(void* pThis);
TaskbarController_UpdateFrameHeight_t
    TaskbarController_UpdateFrameHeight_Original;
void WINAPI TaskbarController_UpdateFrameHeight_Hook(void* pThis) {
    if (IsVerticalTaskbar()) {
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }
    LONG taskbarFrameOffset = GetTaskbarFrameOffset();
    if (!taskbarFrameOffset) {
        Wh_Log(L"Error: taskbarFrameOffset is invalid");
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }
    void* taskbarFrame = *(void**)((BYTE*)pThis + taskbarFrameOffset);
    if (!taskbarFrame) {
        Wh_Log(L"Error: taskbarFrame is null");
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }
    FrameworkElement taskbarFrameElement = nullptr;
    ((IUnknown**)taskbarFrame)[1]->QueryInterface(
        winrt::guid_of<FrameworkElement>(),
        winrt::put_abi(taskbarFrameElement));
    if (!taskbarFrameElement) {
        Wh_Log(L"Error: taskbarFrameElement is null");
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }
    taskbarFrameElement.MaxHeight(std::numeric_limits<double>::infinity());
    TaskbarController_UpdateFrameHeight_Original(pThis);
    UpdateTaskbarFrameContentGridHeight(taskbarFrameElement);
}
using SystemTraySecondaryController_UpdateFrameSize_t =
    void(WINAPI*)(void* pThis);
SystemTraySecondaryController_UpdateFrameSize_t
    SystemTraySecondaryController_UpdateFrameSize_Original;
void WINAPI SystemTraySecondaryController_UpdateFrameSize_Hook(void* pThis) {
    g_inSystemTrayController_UpdateFrameSize = true;
    SystemTraySecondaryController_UpdateFrameSize_Original(pThis);
    g_inSystemTrayController_UpdateFrameSize = false;ApplySettingsFromTaskbarThreadGeometryChanged();
}
using SystemTrayFrame_Height_t = void(WINAPI*)(void* pThis, double value);
SystemTrayFrame_Height_t SystemTrayFrame_Height_Original;
void WINAPI SystemTrayFrame_Height_Hook(void* pThis, double value) {
    //
    if (!IsVerticalTaskbar() && g_inSystemTrayController_UpdateFrameSize &&
        g_taskbarHeight) {
        // Set the system tray height explicitly, otherwise it may not match the
        // custom taskbar height.
        value = g_taskbarHeight;
    }
    SystemTrayFrame_Height_Original(pThis, value);
}
// The height setter in builds with newer C++/WinRT versions.
FrameworkElement_SetDouble_t SystemTrayFrame_SetDouble_Original;
void WINAPI SystemTrayFrame_SetDouble_Hook(void* pThis,
                                           void* method,
                                           double* value) {
    //
    if (g_inSystemTrayController_UpdateFrameSize && g_taskbarHeight &&
        GetVcallThunkVtableOffset(method) == kFrameworkElementPutHeightOffset &&
        !IsVerticalTaskbar()) {
        double height = g_taskbarHeight;
        SystemTrayFrame_SetDouble_Original(pThis, method, &height);
        return;
    }
    SystemTrayFrame_SetDouble_Original(pThis, method, value);
}
// The omni button style and the show desktop button column width are picked by
// comparing the frame height with the stock 24 (collapsed), 32 (small) and 72
// (tablet posture), and collapsed omni buttons don't take input. The checks get
// the stock height, and only they do, as the linker folds the height getter
// with the one of unrelated elements, such as the taskbar frame, on some
// builds.
thread_local bool g_inSystemTrayFrameModeCheck;
using SystemTrayFrame_GetStyle_t = int(WINAPI*)(void* pThis, void** style);
SystemTrayFrame_GetStyle_t SystemTrayFrame_GetStyle_Original;
int WINAPI SystemTrayFrame_GetStyle_Hook(void* pThis, void** style) {
    g_inSystemTrayFrameModeCheck = true;
    int ret = SystemTrayFrame_GetStyle_Original(pThis, style);
    g_inSystemTrayFrameModeCheck = false;
    return ret;
}
using SystemTrayFrame_GetShowDesktopButtonColumnWidth_t =
    int(WINAPI*)(void* pThis, double* width);
SystemTrayFrame_GetShowDesktopButtonColumnWidth_t
    SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original;
int WINAPI SystemTrayFrame_GetShowDesktopButtonColumnWidth_Hook(void* pThis,
                                                                double* width) {
    g_inSystemTrayFrameModeCheck = true;
    int ret =
        SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original(pThis, width);
    g_inSystemTrayFrameModeCheck = false;
    return ret;
}
using SystemTrayFrame_Height_get_t = double(WINAPI*)(void* pThis);
SystemTrayFrame_Height_get_t SystemTrayFrame_Height_get_Original;
double WINAPI SystemTrayFrame_Height_get_Hook(void* pThis) {
    //
    if (g_inSystemTrayFrameModeCheck && !IsVerticalTaskbar() &&
        g_originalTaskbarHeight) {
        return g_originalTaskbarHeight;
    }
    return SystemTrayFrame_Height_get_Original(pThis);
}
// The system tray takes the taskbar mode from the extent it's measured with, so
// a custom height matching a stock one (24, 32, 72) gives it that mode's tray
// icon spacing and compact clock. It gets the stock extent, while the elements
// it lays out are measured with the custom one.
thread_local winrt::Windows::Foundation::Size*
    g_systemTrayFrameMeasureOverrideSize;
using FrameworkElementOverrides_MeasureOverride_t =
    winrt::Windows::Foundation::Size*(
        WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size* result,
                 winrt::Windows::Foundation::Size* availableSize);
FrameworkElementOverrides_MeasureOverride_t
    FrameworkElementOverrides_MeasureOverride_Original;
winrt::Windows::Foundation::Size* WINAPI
FrameworkElementOverrides_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size* result,
    winrt::Windows::Foundation::Size* availableSize) {
    //
    // The system tray frame calls this once, right away, so consume the size to
    // keep it from reaching the elements measured further down.
    if (g_systemTrayFrameMeasureOverrideSize) {
        availableSize = g_systemTrayFrameMeasureOverrideSize;
        g_systemTrayFrameMeasureOverrideSize = nullptr;
    }
    return FrameworkElementOverrides_MeasureOverride_Original(pThis, result,
                                                              availableSize);
}
using SystemTrayFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
SystemTrayFrame_MeasureOverride_t SystemTrayFrame_MeasureOverride_Original;
int WINAPI SystemTrayFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    FrameworkElement systemTrayFrameElement = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(systemTrayFrameElement));
    if (systemTrayFrameElement) {
        ApplyFrameHeightMatchingWindow(systemTrayFrameElement);
    }
    // The substitution needs the hook that hands the real available size back
    // to the measure, and has nothing to fix for a vertical taskbar, which
    // marks the mode with the width, not the customized height.
    if (!g_originalTaskbarHeight ||
        !FrameworkElementOverrides_MeasureOverride_Original ||
        IsVerticalTaskbar()) {
        return SystemTrayFrame_MeasureOverride_Original(pThis, size,
                                                        resultSize);
    }
    winrt::Windows::Foundation::Size availableSize = size;
    size.Height = static_cast<float>(g_originalTaskbarHeight);
    g_systemTrayFrameMeasureOverrideSize = &availableSize;
    int ret = SystemTrayFrame_MeasureOverride_Original(pThis, size, resultSize);
    g_systemTrayFrameMeasureOverrideSize = nullptr;
    return ret;
}
using TaskbarFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original;
int WINAPI TaskbarFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    g_hookCallCounter++;
    // The XAML scale is only known once the frame is in the visual tree, which
    // it is when measured.
    FrameworkElement taskbarFrameElement = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(taskbarFrameElement));
    if (taskbarFrameElement &&
        ApplyFrameHeightMatchingWindow(taskbarFrameElement)) {
        UpdateTaskbarFrameContentGridHeight(taskbarFrameElement);
    }
    int ret = TaskbarFrame_MeasureOverride_Original(pThis, size, resultSize);
    g_pendingMeasureOverride = false;
    g_hookCallCounter--;
    return ret;
}
// The small frame state is picked by comparing the frame size against the stock
// 32, which a customized taskbar height matches by coincidence, so the buttons
// are laid out for a posture the taskbar isn't in, most visibly the widgets
// button, which renders its card for the small extent. The taskbar is made to
// see the regular size anyway.
using TaskbarFrame_UpdateIsSmallFrame_t = void(WINAPI*)(void* pThis,
                                                        bool isSmallFrame);
TaskbarFrame_UpdateIsSmallFrame_t TaskbarFrame_UpdateIsSmallFrame_Original;
void WINAPI TaskbarFrame_UpdateIsSmallFrame_Hook(void* pThis,
                                                 bool isSmallFrame) {
    Wh_Log(L"> isSmallFrame=%d", isSmallFrame);
    if (isSmallFrame && !g_unloading) {
        Wh_Log(L"Setting isSmallFrame to false");
        isSmallFrame = false;
    }
    TaskbarFrame_UpdateIsSmallFrame_Original(pThis, isSmallFrame);
}
// TaskbarFrame looks the button extents up in the resource dictionary once, in
// OnApplyTemplate, and keeps them. The overflow flyout looks them up again and
// fail-fasts unless the metrics extent is one of them, crashing explorer if the
// customized width changed in between, so the metrics get the current extent.
using TaskbarFrame_GetMetrics_t = void*(WINAPI*)(void* pThis, void* metrics);
TaskbarFrame_GetMetrics_t TaskbarFrame_GetMetrics_Original;
void* WINAPI TaskbarFrame_GetMetrics_Hook(void* pThis, void* metrics) {
    g_inTaskbarFrame_GetMetrics = true;
    g_TaskbarFrame_GetMetrics_iconHeight.reset();
    void* ret = TaskbarFrame_GetMetrics_Original(pThis, metrics);
    g_inTaskbarFrame_GetMetrics = false;
    std::optional<double> iconHeight = g_TaskbarFrame_GetMetrics_iconHeight;
    // Without dynamic icon scaling, the icon height isn't consulted and the
    // extent can't be told. 32 is the tablet posture extent, which isn't
    // customized.
    if (!iconHeight || *iconHeight == 32) {
        return ret;
    }
    double newValue;
    if (*iconHeight == 16) {
        // Either the small extent or the uncustomized small frame extent, but
        // the small button width is a value the overflow flyout accepts, so it
        // fits both.
        newValue = g_unloading ? 32 : g_settings_tbiconsize.taskbarButtonWidthSmall;
    } else {
        newValue = g_unloading ? 44 : g_settings_tbiconsize.taskbarButtonWidth;
    }
    // The button extent is the second member of TaskbarFrameMetrics.
    double* buttonExtent = (double*)((BYTE*)metrics + sizeof(double));
    if (*buttonExtent >= 1 && *buttonExtent < 10000 &&
        *buttonExtent != newValue) {
        Wh_Log(L"Updating button extent for TaskbarFrame metrics: %f->%f",
               *buttonExtent, newValue);
        *buttonExtent = newValue;
    }
    return ret;
}
using TaskListButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateButtonPadding_t
    TaskListButton_UpdateButtonPadding_Original;
void WINAPI TaskListButton_UpdateButtonPadding_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);
    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_UpdateButtonPadding_Original(pThis);
        return;
    }
    // Make sure to use a different value for other calculations such as
    // padding. Value 16 and 32 have special treatment.
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = g_smallIconSize ? 16 : 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }
    TaskListButton_UpdateButtonPadding_Original(pThis);
    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}
using TaskListButton_OverlayIcon_t = void(WINAPI*)(void* pThis, void* param1);
TaskListButton_OverlayIcon_t TaskListButton_OverlayIcon_Original;
void WINAPI TaskListButton_OverlayIcon_Hook(void* pThis, void* param1) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);
    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_OverlayIcon_Original(pThis, param1);
        return;
    }
    // Value 16 causes badges to be shown as a small dot. There are still some
    // glitches with the badges, e.g. switching from large icons to small icons
    // doesn't update from the badge to the dot, but new badges are shown as
    // dots with small icons. Fixing it might require hooking several additional
    // functions. Maybe one day...
    //
    // This hook handles non-UWP badges (e.g. the Win7 taskbar sample).
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }
    TaskListButton_OverlayIcon_Original(pThis, param1);
    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}
using TaskListButton_UpdateBadge_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateBadge_t TaskListButton_UpdateBadge_Original;
void WINAPI TaskListButton_UpdateBadge_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);
    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_UpdateBadge_Original(pThis);
        return;
    }
    // Value 16 causes badges to be shown as a small dot. There are still some
    // glitches with the badges, e.g. switching from large icons to small icons
    // doesn't update from the badge to the dot, but new badges are shown as
    // dots with small icons. Fixing it might require hooking several additional
    // functions. Maybe one day...
    //
    // This hook handles UWP badges (e.g. Unigram).
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }
    TaskListButton_UpdateBadge_Original(pThis);
    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}
using TaskListButton_UpdateMultiWindowClip_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateMultiWindowClip_t
    TaskListButton_UpdateMultiWindowClip_Original;
void WINAPI TaskListButton_UpdateMultiWindowClip_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);
    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_UpdateMultiWindowClip_Original(pThis);
        return;
    }
    // The size which decides whether the clip has to be recreated is picked by
    // comparing the icon height against 16, which a customized icon size may
    // match by coincidence, so it gets the posture height.
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = g_smallIconSize ? 16 : 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }
    TaskListButton_UpdateMultiWindowClip_Original(pThis);
    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}
using TaskListButton_CreateMultiWindowClip_t = void(WINAPI*)(void* pThis);
TaskListButton_CreateMultiWindowClip_t
    TaskListButton_CreateMultiWindowClip_Original;
void WINAPI TaskListButton_CreateMultiWindowClip_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);
    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_CreateMultiWindowClip_Original(pThis);
        return;
    }
    // The clip of the strip which marks a group of windows is picked the same
    // way. UpdateVisualStates calls this directly, without going through
    // UpdateMultiWindowClip.
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = g_smallIconSize ? 16 : 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }
    TaskListButton_CreateMultiWindowClip_Original(pThis);
    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}
void* TaskListButton_UpdateIconColumnDefinition_Original;
LONG GetMediumTaskbarButtonExtentOffset() {
    static LONG mediumTaskbarButtonExtentOffset = []() -> LONG {
#if defined(_M_X64)
        // Search for movsd followed by subsd. In newer builds with vertical
        // taskbar support, there may be an additional movsd without a matching
        // subsd above.
        //
        // f20f10b648030000 movsd   xmm6,mmword ptr [rsi+348h]
        // f20f5cb680030000 subsd   xmm6,mmword ptr [rsi+380h]
        // f20f5cb690030000 subsd   xmm6,mmword ptr [rsi+390h]
        const BYTE* start =
            (const BYTE*)TaskListButton_UpdateIconColumnDefinition_Original;
        const BYTE* end = start + 0x200;
        LONG offsetCandidate = 0;
        LONG offset = 0;
        for (const BYTE* p = start; p != end; p++) {
            if (p[0] == 0xF2 && p[1] == 0x0F && p[2] == 0x10 &&
                (p[3] & 0xC0) == 0x80) {
                offsetCandidate = *(LONG*)(p + 4);
            }
            if (p[0] == 0xF2 && p[1] == 0x44 && p[2] == 0x0F && p[3] == 0x10 &&
                (p[4] & 0xC0) == 0x80) {
                offsetCandidate = *(LONG*)(p + 5);
            }
            if (p[0] == 0xF2 && p[1] == 0x0F && p[2] == 0x5C &&
                (p[3] & 0xC0) == 0x80) {
                offset = offsetCandidate;
                break;
            }
            if (p[0] == 0xF2 && p[1] == 0x44 && p[2] == 0x0F && p[3] == 0x5C &&
                (p[4] & 0xC0) == 0x80) {
                offset = offsetCandidate;
                break;
            }
        }
        Wh_Log(L"mediumTaskbarButtonExtentOffset=0x%X", offset);
        return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
#elif defined(_M_ARM64)
        // ...
        // fd41b670 ldr  d16,[x19,#0x368]
        // fd419e71 ldr  d17,[x19,#0x338]
        // 1e703a31 fsub d17,d17,d16
        // fd41be70 ldr  d16,[x19,#0x378]
        // 1e703a28 fsub d8,d17,d16
        const DWORD* start =
            (const DWORD*)TaskListButton_UpdateIconColumnDefinition_Original;
        const DWORD* end = start + 0x80;
        std::regex regexLdr(R"(ldr\s+(d\d+), \[(x\d+), #0x([0-9a-f]+)\])");
        std::regex regexLdrOther(R"(ldr\s+(d\d+),.*)");
        std::regex regexFsub(R"(fsub\s+d\d+, (d\d+), (d\d+))");
        struct {
            std::string reg;
            std::string regSrc;
            LONG offset;
        } ldrs[32];
        size_t ldrCount = 0;
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result;
            if (!Wh_Disasm((void*)p, &result)) {
                break;
            }
            std::string_view s = result.text;
            if (s == "ret") {
                break;
            }
            if (ldrCount == ARRAYSIZE(ldrs)) {
                Wh_Log(L"Too many ldr instructions");
                break;
            }
            std::match_results<std::string_view::const_iterator> matchLdr;
            if (std::regex_match(s.begin(), s.end(), matchLdr, regexLdr)) {
                // Wh_Log(L"%S", result.text);
                std::string reg = matchLdr[1];
                std::string regSrc = matchLdr[2];
                LONG offset = std::stoull(matchLdr[3], nullptr, 16);
                ldrs[ldrCount++] = {std::move(reg), std::move(regSrc), offset};
                continue;
            }
            std::match_results<std::string_view::const_iterator> matchLdrOther;
            if (std::regex_match(s.begin(), s.end(), matchLdrOther,
                                 regexLdrOther)) {
                // Wh_Log(L"%S", result.text);
                std::string reg = matchLdrOther[1];
                ldrs[ldrCount++] = {std::move(reg), std::string(), 0};
                continue;
            }
            std::match_results<std::string_view::const_iterator> matchFsub;
            if (std::regex_match(s.begin(), s.end(), matchFsub, regexFsub)) {
                // Wh_Log(L"%S", result.text);
                std::string regA = matchFsub[1];
                std::string regB = matchFsub[2];
                std::remove_reference_t<decltype(ldrs[0])>* ldrA = nullptr;
                std::remove_reference_t<decltype(ldrs[0])>* ldrB = nullptr;
                for (size_t i = 0; i < ldrCount; i++) {
                    const auto& [ldrReg, ldrRegSrc, ldrOffset] =
                        ldrs[ldrCount - 1 - i];
                    if (!ldrA && ldrReg == regA) {
                        ldrA = &ldrs[ldrCount - 1 - i];
                    }
                    if (!ldrB && ldrReg == regB) {
                        ldrB = &ldrs[ldrCount - 1 - i];
                    }
                }
                if (ldrA && ldrB && ldrA->regSrc == ldrB->regSrc) {
                    LONG offset = ldrA->offset;
                    Wh_Log(L"mediumTaskbarButtonExtentOffset=0x%X", offset);
                    return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
                }
            }
        }
#else
#error "Unsupported architecture"
#endif
        Wh_Log(L"Error: mediumTaskbarButtonExtentOffset not found");
        return 0;
    }();
    return mediumTaskbarButtonExtentOffset;
}
void TaskListButton_UpdateIconColumnDefinition_InitOffsets() {
    GetMediumTaskbarButtonExtentOffset();
}
// UpdateVisualStates reads the icon height both as the posture marker and as
// the progress indicator size. It gets the posture height, and the progress
// indicator gets the customized height back.
thread_local double g_taskListButtonPostureIconHeight;
thread_local double g_taskListButtonCustomIconHeight;
using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original;
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    if (TaskListButton_UpdateIconColumnDefinition_Original &&
        (g_applyingSettings || g_taskbarButtonWidthCustomized)) {
        LONG mediumTaskbarButtonExtentOffset =
            GetMediumTaskbarButtonExtentOffset();
        if (mediumTaskbarButtonExtentOffset) {
            bool updateButtonPadding = false;
            double* mediumTaskbarButtonExtent =
                (double*)((BYTE*)pThis + mediumTaskbarButtonExtentOffset);
            if (*mediumTaskbarButtonExtent >= 1 &&
                *mediumTaskbarButtonExtent < 10000) {
                double newValue =
                    g_unloading ? 44 : g_settings_tbiconsize.taskbarButtonWidth;
                if (newValue != *mediumTaskbarButtonExtent) {
                    Wh_Log(
                        L"Updating MediumTaskbarButtonExtent for "
                        L"TaskListButton: %f->%f",
                        *mediumTaskbarButtonExtent, newValue);
                    *mediumTaskbarButtonExtent = newValue;
                    updateButtonPadding = true;
                }
            }
            double* smallTaskbarButtonExtent =
                g_hasDynamicIconScaling ? mediumTaskbarButtonExtent - 1
                                        : nullptr;
            if (smallTaskbarButtonExtent && *smallTaskbarButtonExtent >= 1 &&
                *smallTaskbarButtonExtent < 10000) {
                double newValue =
                    g_unloading ? 32 : g_settings_tbiconsize.taskbarButtonWidthSmall;
                if (newValue != *smallTaskbarButtonExtent) {
                    Wh_Log(
                        L"Updating SmallTaskbarButtonExtent for "
                        L"TaskListButton: %f->%f",
                        *smallTaskbarButtonExtent, newValue);
                    *smallTaskbarButtonExtent = newValue;
                    updateButtonPadding = true;
                }
            }
            if (updateButtonPadding) {
                g_taskbarButtonWidthCustomized = true;
                TaskListButton_UpdateButtonPadding_Hook(pThis);
            }
        } else {
            Wh_Log(L"Error: mediumTaskbarButtonExtentOffset is invalid");
        }
    }
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (g_hasDynamicIconScaling && !g_unloading) {
        if (size_t iconHeightOffset = GetIconHeightOffset()) {
            iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
            prevIconHeight = *iconHeight;
            double newIconHeight = g_smallIconSize ? 16 : 24;
            Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight,
                   newIconHeight);
            *iconHeight = newIconHeight;
            g_taskListButtonPostureIconHeight = newIconHeight;
            g_taskListButtonCustomIconHeight = prevIconHeight;
        }
    }
    TaskListButton_UpdateVisualStates_Original(pThis);
    if (iconHeight) {
        g_taskListButtonPostureIconHeight = 0;
        *iconHeight = prevIconHeight;
    }
    if (g_applyingSettings && !g_hasDynamicIconScaling) {
        FrameworkElement taskListButtonElement = nullptr;
        ((IUnknown*)pThis + 3)
            ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                             winrt::put_abi(taskListButtonElement));
        if (taskListButtonElement) {
            if (auto iconPanelElement =
                    FindChildByName(taskListButtonElement, L"IconPanel")) {
                if (auto iconElement =
                        FindChildByName(iconPanelElement, L"Icon")) {
                    double iconSize = g_unloading ? 24 : g_settings_tbiconsize.iconSize;
                    iconElement.Width(iconSize);
                    iconElement.Height(iconSize);
                }
            }
        }
    }
}
// Taskbar extensions, such as the search button, size their icons with the
// height the host keeps, so it stays customized. UpdateDefaultWidth is the only
// place which uses it as a posture marker, so only it gets the stock height.
using TaskbarComponentHost_IconHeight_t = void(WINAPI*)(void* pThis,
                                                        double height);
TaskbarComponentHost_IconHeight_t TaskbarComponentHost_IconHeight_Original;
size_t GetTaskbarComponentHostIconHeightOffset() {
    static size_t iconHeightOffset = []() -> size_t {
        if (!TaskbarComponentHost_IconHeight_Original) {
            Wh_Log(L"Error: TaskbarComponentHost_IconHeight_Original is null");
            return 0;
        }
        // The setter compares the member before assigning it, so the offset
        // is taken from that load.
        size_t offset =
#if defined(_M_X64)
            OffsetFromAssemblyRegex(
                (void*)TaskbarComponentHost_IconHeight_Original, 0,
                std::regex(R"(movsd xmm\d+, qword ptr \[rcx\+0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#elif defined(_M_ARM64)
            OffsetFromAssemblyRegex(
                (void*)TaskbarComponentHost_IconHeight_Original, 0,
                std::regex(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#else
#error "Unsupported architecture"
#endif
        Wh_Log(L"taskbarComponentHostIconHeightOffset=0x%X", offset);
        return offset > 0xFFFF ? 0 : offset;
    }();
    return iconHeightOffset;
}
void TaskbarComponentHost_IconHeight_InitOffsets() {
    GetTaskbarComponentHostIconHeightOffset();
}
using TaskbarComponentHost_UpdateDefaultWidth_t = void(WINAPI*)(void* pThis);
TaskbarComponentHost_UpdateDefaultWidth_t
    TaskbarComponentHost_UpdateDefaultWidth_Original;
void WINAPI TaskbarComponentHost_UpdateDefaultWidth_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (g_hasDynamicIconScaling && !g_unloading) {
        if (size_t iconHeightOffset =
                GetTaskbarComponentHostIconHeightOffset()) {
            iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
            prevIconHeight = *iconHeight;
            double newIconHeight = g_smallIconSize ? 16 : 24;
            Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight,
                   newIconHeight);
            *iconHeight = newIconHeight;
        }
    }
    TaskbarComponentHost_UpdateDefaultWidth_Original(pThis);
    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}
using ExperienceToggleButton_IconHeight_get_t = double(WINAPI*)(void* pThis);
ExperienceToggleButton_IconHeight_get_t
    ExperienceToggleButton_IconHeight_get_Original;
using ExperienceToggleButton_IconHeight_set_t = void(WINAPI*)(void* pThis,
                                                              double height);
ExperienceToggleButton_IconHeight_set_t
    ExperienceToggleButton_IconHeight_set_Original;
// The icon height setter calls UpdateButtonPadding, reentering the hook below,
// where the flag suppresses it: the padding is calculated with the posture
// height anyway.
thread_local bool g_inExperienceToggleButton_IconHeight;
void SetExperienceToggleButtonIconHeight(void* pThis, double height) {
    g_inExperienceToggleButton_IconHeight = true;
    ExperienceToggleButton_IconHeight_set_Original(pThis, height);
    g_inExperienceToggleButton_IconHeight = false;
}
// The widget content is laid out for the stock icon size, so its margins are
// scaled to the customized one.
void UpdateAugmentedEntryPointContent(FrameworkElement panelElement) {
    FrameworkElement augmentedEntryPointContentGrid =
        FindChildByName(panelElement, L"AugmentedEntryPointContentGrid");
    if (!augmentedEntryPointContentGrid) {
        return;
    }
    double marginValue = static_cast<double>(40 - g_settings_tbiconsize.iconSize) / 2;
    if (marginValue < 0) {
        marginValue = 0;
    }
    EnumChildElements(augmentedEntryPointContentGrid, [marginValue](
                                                          FrameworkElement
                                                              child) {
        if (winrt::get_class_name(child) != L"Windows.UI.Xaml.Controls.Grid") {
            return false;
        }
        FrameworkElement panelGrid =
            FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid");
        if (!panelGrid) {
            return false;
        }
        FrameworkElement panel = FindChildByClassName(
            panelGrid, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel");
        if (!panel) {
            return false;
        }
        Wh_Log(L"Processing %f x %f widget", panelGrid.Width(),
               panelGrid.Height());
        double labelsTopBorderExtraMargin = 0;
        bool widePanel = panelGrid.Width() > panelGrid.Height();
        if (widePanel) {
            auto margin = Thickness{3, 3, 3, 3};
            if (!g_unloading && marginValue <= 3) {
                labelsTopBorderExtraMargin = 3 - marginValue;
                margin.Left = marginValue;
                margin.Top = marginValue;
                // Logically these should be marginValue too, but having no
                // right/bottom margin doesn't seem to matter, while having
                // values which are too tight sometimes cause the icon to
                // disappear for some reason. Relevant issue:
                // https://github.com/ramensoftware/windhawk-mods/issues/726
                margin.Right = 0;
                margin.Bottom = 0;
            }
            Wh_Log(L"Setting Margin=%f,%f,%f,%f for panel", margin.Left,
                   margin.Top, margin.Right, margin.Bottom);
            panel.Margin(margin);
            panelGrid.VerticalAlignment(g_unloading
                                            ? VerticalAlignment::Stretch
                                            : VerticalAlignment::Center);
        } else {
            auto margin = Thickness{8, 8, 8, 8};
            if (!g_unloading) {
                margin.Left = marginValue;
                margin.Top = marginValue;
                // Logically these should be marginValue too, but having no
                // right/bottom margin doesn't seem to matter, while having
                // values which are too tight sometimes cause the icon to
                // disappear for some reason. Relevant issue:
                // https://github.com/ramensoftware/windhawk-mods/issues/726
                margin.Right = 0;
                margin.Bottom = 0;
                if (g_taskbarHeight < 48) {
                    margin.Top -= static_cast<double>(48 - g_taskbarHeight) / 2;
                    if (margin.Top < 0) {
                        margin.Top = 0;
                    }
                }
            }
            Wh_Log(L"Setting Margin=%f,%f,%f,%f for panel", margin.Left,
                   margin.Top, margin.Right, margin.Bottom);
            panel.Margin(margin);
        }
        FrameworkElement tickerGrid = panel;
        if ((tickerGrid = FindChildByClassName(
                 tickerGrid, L"Windows.UI.Xaml.Controls.Border")) &&
            (tickerGrid = FindChildByClassName(
                 tickerGrid, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (tickerGrid = FindChildByClassName(
                 tickerGrid, L"Windows.UI.Xaml.Controls.Grid"))) {
            // OK.
        } else {
            return false;
        }
        double badgeMaxValue = g_unloading ? 24 : 40 - marginValue * 2;
        FrameworkElement badgeSmall = tickerGrid;
        if ((badgeSmall = FindChildByName(badgeSmall, L"SmallTicker1")) &&
            (badgeSmall = FindChildByClassName(
                 badgeSmall, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (badgeSmall =
                 FindChildByName(badgeSmall, L"BadgeAnchorSmallTicker"))) {
            Wh_Log(L"Setting MaxWidth=%f, MaxHeight=%f for small badge",
                   badgeMaxValue, badgeMaxValue);
            badgeSmall.MaxWidth(badgeMaxValue);
            badgeSmall.MaxHeight(badgeMaxValue);
        }
        FrameworkElement badgeLarge = tickerGrid;
        if ((badgeLarge = FindChildByName(badgeLarge, L"LargeTicker1")) &&
            (badgeLarge = FindChildByClassName(
                 badgeLarge, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (badgeLarge =
                 FindChildByName(badgeLarge, L"BadgeAnchorLargeTicker"))) {
            Wh_Log(L"Setting MaxWidth=%f, MaxHeight=%f for large badge",
                   badgeMaxValue, badgeMaxValue);
            badgeLarge.MaxWidth(badgeMaxValue);
            badgeLarge.MaxHeight(badgeMaxValue);
        }
        FrameworkElement labelsBorder = tickerGrid;
        if ((labelsBorder = FindChildByName(labelsBorder, L"LargeTicker2"))) {
            auto margin = Thickness{0, labelsTopBorderExtraMargin, 0, 0};
            Wh_Log(L"Setting Margin=%f,%f,%f,%f for labels border", margin.Left,
                   margin.Top, margin.Right, margin.Bottom);
            labelsBorder.Margin(margin);
        }
        return false;
    });
}
using ExperienceToggleButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
ExperienceToggleButton_UpdateButtonPadding_t
    ExperienceToggleButton_UpdateButtonPadding_Original;double GetEffectiveTaskbarButtonTargetWidth();
bool EnsureElementTaskbarButtonWidth(FrameworkElement const& element,
                                     double targetWidth,
                                     bool allowHardWidth);
void WINAPI ExperienceToggleButton_UpdateButtonPadding_Hook(void* pThis) {
ExperienceToggleButton_UpdateButtonPadding_Original(pThis);
if (g_hasDynamicIconScaling && g_unloading) {
    return;
}
FrameworkElement toggleButtonElement = nullptr;
((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                       winrt::put_abi(toggleButtonElement));
if (!toggleButtonElement) {
    return;
}
auto panelElement =
    FindChildByName(toggleButtonElement, L"ExperienceToggleButtonRootPanel")
        .try_as<Controls::Grid>();
if (!panelElement) {
    return;
}
auto className = winrt::get_class_name(toggleButtonElement);
if (className != L"Taskbar.ExperienceToggleButton" &&
    className != L"Taskbar.SearchBoxButton") {
    return;
}
if (className == L"Taskbar.SearchBoxButton" && panelElement.Margin() != Thickness{}) {
    return;
}
const double targetWidth = GetEffectiveTaskbarButtonTargetWidth();
const bool allowHardWidth =
    className != L"Taskbar.SearchBoxButton" ||
    !FindChildByName(panelElement, L"SearchBoxTextBlock");
bool changed = EnsureElementTaskbarButtonWidth(toggleButtonElement, targetWidth, allowHardWidth);
changed = EnsureElementTaskbarButtonWidth(panelElement, targetWidth, allowHardWidth) || changed;
if (changed) {
    Wh_Log(L"Updating taskbar button width for %s to %f", className.c_str(), targetWidth);
    panelElement.UpdateLayout();
}
}
// The search box sizes the icon next to its text with the same property, so
// only the icon-only button gets the customized icon size. The template, which
// the button width code tells the modes apart by, isn't applied when the
// taskbar first hands the icon height over, so the class name is used here.
bool IsSearchIconButton(void* pThis) {
    FrameworkElement buttonElement = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(buttonElement));
    if (!buttonElement) {
        return false;
    }
    return winrt::get_class_name(buttonElement) !=
           L"SearchUx.SearchUI.SearchBoxButton";
}
// The search button sizes its icon with the icon height it's bound to, which
// the taskbar hands over as the stock height of the current posture.
using SearchButtonBase_IconHeight_t = void(WINAPI*)(void* pThis, double height);
SearchButtonBase_IconHeight_t SearchButtonBase_IconHeight_Original;
// The icon height property setter ends with a virtual call to
// UpdateButtonPadding, so setting it reenters the hook below. The padding is
// calculated there with the posture height anyway, and the nested run of the
// restoring call would only put the customized height back in its place.
thread_local bool g_inSearchButtonBase_IconHeight;
void SetSearchButtonIconHeight(void* pThis, double height) {
    g_inSearchButtonBase_IconHeight = true;
    SearchButtonBase_IconHeight_Original(pThis, height);
    g_inSearchButtonBase_IconHeight = false;
}
void WINAPI SearchButtonBase_IconHeight_Hook(void* pThis, double height) {
    Wh_Log(L"> height=%f", height);
    if (!g_unloading && IsSearchIconButton(pThis)) {
        double iconSize =
            g_smallIconSize ? g_settings_tbiconsize.iconSizeSmall : g_settings_tbiconsize.iconSize;
        if (height != iconSize) {
            Wh_Log(L"Setting height: %f->%f", height, iconSize);
            height = iconSize;
        }
    }
    SearchButtonBase_IconHeight_Original(pThis, height);
}
Controls::Grid GetSearchButtonRootPanel(FrameworkElement buttonElement) {
    auto panelElement =
        FindChildByName(buttonElement, L"SearchBoxButtonRootPanel")
            .try_as<Controls::Grid>();
    if (!panelElement) {
        return nullptr;
    }
    // Only if search icon and not a search box.
    if (FindChildByName(panelElement, L"SearchBoxTextBlock")) {
        return nullptr;
    }
    return panelElement;
}
void SetSearchButtonRootPanelWidth(Controls::Grid panelElement) {
    double buttonWidth = panelElement.Width();
    if (!(buttonWidth > 0)) {
        return;
    }
    auto buttonPadding = panelElement.Padding();
    double defaultWidth = g_smallIconSize ? 32 : 44;
    double overrideWidth =
        g_unloading ? defaultWidth
                    : (g_smallIconSize ? g_settings_tbiconsize.taskbarButtonWidthSmall
                                       : g_settings_tbiconsize.taskbarButtonWidth);
    double newWidth =
        overrideWidth + buttonPadding.Left + buttonPadding.Right - 4;
    if (newWidth != buttonWidth) {
        Wh_Log(L"Updating MediumTaskbarButtonExtent: %f->%f", buttonWidth,
               newWidth);
        panelElement.Width(newWidth);
    }
}
// The search button applies the button extent to its root panel on template
// apply and on icon height changes, neither of which a settings change has to
// go through, so the width is applied again in the measure pass.
using SearchButtonBase_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
SearchButtonBase_MeasureOverride_t SearchButtonBase_MeasureOverride_Original;
int WINAPI SearchButtonBase_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    FrameworkElement buttonElement = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(buttonElement));
    if (buttonElement) {
        if (auto panelElement = GetSearchButtonRootPanel(buttonElement)) {
            SetSearchButtonRootPanelWidth(panelElement);
        }
    }
    return SearchButtonBase_MeasureOverride_Original(pThis, size, resultSize);
}
using SearchButtonBase_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
SearchButtonBase_UpdateButtonPadding_t
    SearchButtonBase_UpdateButtonPadding_Original;
void WINAPI SearchButtonBase_UpdateButtonPadding_Hook(void* pThis) {
SearchButtonBase_UpdateButtonPadding_Original(pThis);
if (g_hasDynamicIconScaling && g_unloading) {
    return;
}
FrameworkElement toggleButtonElement = nullptr;
((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                       winrt::put_abi(toggleButtonElement));
if (!toggleButtonElement) {
    return;
}
auto panelElement =
    FindChildByName(toggleButtonElement, L"SearchBoxButtonRootPanel")
        .try_as<Controls::Grid>();
if (!panelElement) {
    return;
}
if (FindChildByName(panelElement, L"SearchBoxTextBlock")) {
    return;
}
const double targetWidth = GetEffectiveTaskbarButtonTargetWidth();
bool changed = EnsureElementTaskbarButtonWidth(toggleButtonElement, targetWidth, true);
changed = EnsureElementTaskbarButtonWidth(panelElement, targetWidth, true) || changed;
if (changed) {
    Wh_Log(L"Updating search button width to %f", targetWidth);
    panelElement.UpdateLayout();
}
}
// The hooked setters are folded with the ones of other element types, and other
// elements are given the posture height as well, such as the running indicator,
// whose small posture extent is 16.
bool IsProgressBarPostureWidth(void* pThis, double width) {
    return g_taskListButtonPostureIconHeight &&
           width == g_taskListButtonPostureIconHeight &&
           IsRuntimeClass(pThis, L"Microsoft.UI.Xaml.Controls.ProgressBar");
}
using ProgressBar_Width_t = void(WINAPI*)(void* pThis, double width);
ProgressBar_Width_t ProgressBar_Width_Original;
void WINAPI ProgressBar_Width_Hook(void* pThis, double width) {
    Wh_Log(L"> width=%f", width);
    if (IsProgressBarPostureWidth(pThis, width)) {
        width = g_taskListButtonCustomIconHeight;
        Wh_Log(L"Setting width: %f->%f", g_taskListButtonPostureIconHeight,
               width);
    }
    ProgressBar_Width_Original(pThis, width);
}
// The width setter in builds with newer C++/WinRT versions.
FrameworkElement_SetDouble_t ProgressBar_SetDouble_Original;
void WINAPI ProgressBar_SetDouble_Hook(void* pThis,
                                       void* method,
                                       double* value) {
    if (IsProgressBarPostureWidth(pThis, *value) &&
        GetVcallThunkVtableOffset(method) == kFrameworkElementPutWidthOffset) {
        double width = g_taskListButtonCustomIconHeight;
        Wh_Log(L"Setting width: %f->%f", *value, width);
        ProgressBar_SetDouble_Original(pThis, method, &width);
        return;
    }
    ProgressBar_SetDouble_Original(pThis, method, value);
}
using SHAppBarMessage_t = decltype(&SHAppBarMessage);
SHAppBarMessage_t SHAppBarMessage_Original;
auto WINAPI SHAppBarMessage_Hook(DWORD dwMessage, PAPPBARDATA pData) {
    auto ret = SHAppBarMessage_Original(dwMessage, pData);
    // This is used to position secondary taskbars.
    if (dwMessage == ABM_QUERYPOS && ret && !IsVerticalTaskbar() &&
        g_taskbarHeight) {
        HMONITOR monitor = (HMONITOR)GetProp(pData->hWnd, L"TaskbarMonitor");
        UINT dpiX = 0;
        UINT dpiY = 0;
        if (monitor) {
            GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);
        }
        if (dpiY) {
            pData->rc.top =
                pData->rc.bottom - MulDiv(g_taskbarHeight, dpiY, 96);
        } else {
            Wh_Log(
                L"Error: Can't get monitor DPI: monitor=%p, window=%08X (%s)",
                monitor, (DWORD)(DWORD_PTR)pData->hWnd,
                [pData] {
                    WCHAR className[64] = L"";
                    GetClassName(pData->hWnd, className, ARRAYSIZE(className));
                    return std::wstring(className);
                }()
                    .c_str());
        }
    }
    return ret;
}
static bool TryCorrectShellHookMinRectMessageTai(UINT Msg, WPARAM wParam, LPARAM lParam);using SendMessageTimeoutW_t = decltype(&SendMessageTimeoutW);
SendMessageTimeoutW_t SendMessageTimeoutW_Original;
LRESULT WINAPI SendMessageTimeoutW_Hook(HWND hWnd,
                                        UINT Msg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        UINT fuFlags,
                                        UINT uTimeout,
                                        PDWORD_PTR lpdwResult) {
    if (g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId ==
            GetCurrentThreadId() &&
        !g_unloading && Msg == WM_GETICON && wParam == ICON_BIG &&
        (g_smallIconSize ? g_settings_tbiconsize.iconSizeSmall : g_settings_tbiconsize.iconSize) <=
            16) {
        wParam = ICON_SMALL2;
    }
    LRESULT ret = SendMessageTimeoutW_Original(hWnd, Msg, wParam, lParam,
                                               fuFlags, uTimeout, lpdwResult);
TryCorrectShellHookMinRectMessageTai(Msg, wParam, lParam);
    return ret;
}
void LoadSettingsTBIconSize() {
    const int requestedHeight =
        ReadPositiveIntSettingOrDefault(L"Size.TaskbarHeight", kDefaultTaskbarHeight);
    int taskbarHeight = ClampInt(abs(requestedHeight), kMinTaskbarHeight, kMaxTaskbarHeight);
    const int taskbarOffsetY =
        std::max(0, Wh_GetIntSetting(L"Size.TaskbarOffsetY"));
    const int heightExpansion =
        ((IsSettingOptionTai(L"Size.TaskbarStyle", L"docked") ||
          IsSettingOptionTai(L"Size.TaskbarStyle", L"fullWidth"))
             ? 0
             : (taskbarOffsetY * 2));
    g_settings_tbiconsize.taskbarHeight = ClampInt(
        taskbarHeight + heightExpansion,
        kMinTaskbarHeight,
        kMaxTaskbarHeight + (kDefaultTaskbarOffsetY * 2));
    const int requestedButtonSize =
        ReadPositiveIntSettingOrDefault(L"Buttons.TaskbarButtonSize", kDefaultTaskbarButtonSize);
    const int taskbarButtonSize =
        ClampInt(abs(requestedButtonSize), kMinTaskbarButtonSize, kMaxTaskbarButtonSize);
    g_settings_tbiconsize.taskbarButtonWidth = taskbarButtonSize;
    g_settings_tbiconsize.taskbarButtonWidthSmall = taskbarButtonSize;
    const int requestedIconSize =
        ReadPositiveIntSettingOrDefault(L"Buttons.TaskbarIconSize", kDefaultTaskbarIconSize);
    const int maxIconSize =
        GetMaxTaskbarIconSizeForLayout(g_settings_tbiconsize.taskbarHeight, taskbarButtonSize);
    g_settings_tbiconsize.iconSize = ClampInt(abs(requestedIconSize), kMinTaskbarIconSize, maxIconSize);
    g_settings_tbiconsize.iconSizeSmall =
        std::min(g_settings_tbiconsize.iconSize, kSystemSmallTaskbarIconSize);
}
HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}
bool ProtectAndMemcpy(DWORD protect, void* dst, const void* src, size_t size) {
    DWORD oldProtect;
    if (!VirtualProtect(dst, size, protect, &oldProtect)) {
        return false;
    }
    memcpy(dst, src, size);
    VirtualProtect(dst, size, oldProtect, &oldProtect);
    return true;
}
void ApplySettingsTBIconSize(int taskbarHeight) {
    if (taskbarHeight < 2) {
        taskbarHeight = 2;
    }
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        Wh_Log(L"No taskbar found");
        g_taskbarHeight = taskbarHeight;
        return;
    }
    Wh_Log(L"Applying settings for taskbar %08X",
           (DWORD)(DWORD_PTR)hTaskbarWnd);
    if (!g_taskbarHeight) {
        g_taskbarHeight = g_originalTaskbarHeight;
    }
    if (!g_taskbarHeight) {
        RECT taskbarRect{};
        GetWindowRect(hTaskbarWnd, &taskbarRect);
        HMONITOR monitor = (HMONITOR)GetProp(hTaskbarWnd, L"TaskbarMonitor");
        UINT dpiX = 0;
        UINT dpiY = 0;
        if (monitor) {
            GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);
        }
        if (!dpiY) {
            Wh_Log(L"Error: Can't get monitor DPI: monitor=%p, window=%08X",
                   monitor, (DWORD)(DWORD_PTR)hTaskbarWnd);
            dpiY = 96;
        }
        g_taskbarHeight =
            MulDiv(taskbarRect.bottom - taskbarRect.top, 96, dpiY);
    }
    g_applyingSettings = true;
    if (!IsVerticalTaskbar() && taskbarHeight == g_taskbarHeight) {
        g_pendingMeasureOverride = true;
        // Temporarily change the height to force a UI refresh.
        g_taskbarHeight = taskbarHeight - 1;
        if (!TaskbarConfiguration_GetFrameSize_Original &&
            double_48_value_Original) {
            double tempTaskbarHeight = g_taskbarHeight;
            ProtectAndMemcpy(PAGE_READWRITE, double_48_value_Original,
                             &tempTaskbarHeight, sizeof(double));
        }
        // Trigger TrayUI::_HandleSettingChange.
        SendMessage(hTaskbarWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE,
                    0);
        // Wait for the change to apply.
        WaitForConditionWithTimeout(
        [] { return !g_pendingMeasureOverride.load(); },
        kTaskbarMeasureOverrideTimeoutMs,
        kTaskbarMeasurePollIntervalMs);
    }
    g_pendingMeasureOverride = true;
    g_taskbarHeight = taskbarHeight;
    if (!TaskbarConfiguration_GetFrameSize_Original &&
        double_48_value_Original) {
        double tempTaskbarHeight = g_taskbarHeight;
        ProtectAndMemcpy(PAGE_READWRITE, double_48_value_Original,
                         &tempTaskbarHeight, sizeof(double));
    }
    // Trigger TrayUI::_HandleSettingChange.
    SendMessage(hTaskbarWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0);
    if (!IsVerticalTaskbar()) {
        // Wait for the change to apply.
        WaitForConditionWithTimeout(
        [] { return !g_pendingMeasureOverride.load(); },
        kTaskbarMeasureOverrideTimeoutMs,
        kTaskbarMeasurePollIntervalMs);
    } else {
        g_pendingMeasureOverride = false;
    }
    HWND hReBarWindow32 =
        FindWindowEx(hTaskbarWnd, nullptr, L"ReBarWindow32", nullptr);
    if (hReBarWindow32) {
        HWND hMSTaskSwWClass =
            FindWindowEx(hReBarWindow32, nullptr, L"MSTaskSwWClass", nullptr);
        if (hMSTaskSwWClass) {
            // Trigger CTaskBand::_HandleSyncDisplayChange.
            SendMessage(hMSTaskSwWClass, 0x452, 3, 0);
        }
    }
    g_applyingSettings = false;
}
bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
            &TaskbarSettings_Size_SystemTray_Original,
            TaskbarSettings_Size_SystemTray_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTrayController_GetFrameSize_Original,
            SystemTrayController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2, inlined sometimes.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTraySecondaryController_GetFrameSize_Original,
            SystemTraySecondaryController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_SymbolAddress,
            nullptr,  // Hooked manually, we need the symbol address.
            true,     // Missing in older Windows 11 versions.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Height(double)const )"},
            &SystemTrayFrame_Height_Original,
            SystemTrayFrame_Height_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(void __cdecl winrt::impl::consume_general<struct winrt::Windows::UI::Xaml::IFrameworkElement,struct winrt::SystemTray::SystemTrayFrame,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &>(struct winrt::SystemTray::SystemTrayFrame const *,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &))"},
            &SystemTrayFrame_SetDouble_Original,
            SystemTrayFrame_SetDouble_Hook,
            true,  // From SystemTray.dll 2609.4001.0.6000.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetStyle(void * *))"},
            &SystemTrayFrame_GetStyle_Original,
            SystemTrayFrame_GetStyle_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetShowDesktopButtonColumnWidth(double *))"},
            &SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original,
            SystemTrayFrame_GetShowDesktopButtonColumnWidth_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::implementation::SystemTrayFrame>::Height(void)const )"},
            &SystemTrayFrame_Height_get_Original,
            SystemTrayFrame_Height_get_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElementOverrides<struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size const &)const )"},
            &FrameworkElementOverrides_MeasureOverride_Original,
            FrameworkElementOverrides_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
    };
    if (!HookSymbolsTai(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }
    if (SystemTrayController_UpdateFrameSize_SymbolAddress) {
        SystemTrayController_UpdateFrameSize_InitOffsets();
        WindhawkUtils::SetFunctionHook(
            SystemTrayController_UpdateFrameSize_SymbolAddress,
            SystemTrayController_UpdateFrameSize_Hook,
            &SystemTrayController_UpdateFrameSize_Original);
    }
    HookTrayContextMenuPositionTai(module);
    return true;
}
bool HookTaskbarViewDllSymbols(HMODULE module,
                               bool hookSystemTraySymbolsInline) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] =  //
        {
            {
                // For Windows 11 version 21H2.
                {LR"(__real@4048000000000000)"},
                &double_48_value_Original,
                nullptr,
                true,
            },
            {
                {
                    LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )",
                    // Windows 11 version 21H2.
                    LR"(public: struct winrt::Windows::Foundation::IInspectable __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )",
                },
                &ResourceDictionary_Lookup_TaskbarView_Original,
                ResourceDictionary_Lookup_TaskbarView_Hook,
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListItemViewModel,struct winrt::Taskbar::ITaskListItemViewModel>::GetIconHeight(void *,double *))"},
                &TaskListItemViewModel_GetIconHeight_Original,
                TaskListItemViewModel_GetIconHeight_Hook,
                true,  // Gone in KB5040527 (Taskbar.View.dll 2124.16310.10.0).
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::GetIconHeight(void *,double *))"},
                &TaskListGroupViewModel_GetIconHeight_Original,
                TaskListGroupViewModel_GetIconHeight_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                &TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Original,
                TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Hook,
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(double))"},
                &TaskbarConfiguration_GetIconHeightInViewPixels_double_Original,
                TaskbarConfiguration_GetIconHeightInViewPixels_double_Hook,
                true,  // From Windows 11 version 22H2.
            },
            {
                {LR"(public: double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(void))"},
                &TaskbarConfiguration_GetIconHeightInViewPixels_method_Original,
                TaskbarConfiguration_GetIconHeightInViewPixels_method_Hook,
                true,  // From KB5044384 (October 2024).
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::IconHeight(double))"},
                &TaskListButton_IconHeight_Original,
                nullptr,
                true,  // From KB5058499 (May 2025).
            },
            {
                {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
                &TaskbarSettings_Size_TaskbarView_Original,
                TaskbarSettings_Size_TaskbarView_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                &TaskbarConfiguration_GetFrameSize_Original,
                TaskbarConfiguration_GetFrameSize_Hook,
                true,  // From Windows 11 version 22H2.
            },
#ifdef _M_ARM64
            // In ARM64, the TaskbarConfiguration::GetFrameSize function is
            // inlined. As a workaround, hook
            // TaskbarConfiguration::UpdateFrameSize which its inlined in and do
            // some ugly assembly tinkering.
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::UpdateFrameSize(void))"},
                &TaskbarConfiguration_UpdateFrameSize_SymbolAddress,
                nullptr,  // Hooked manually, we need the symbol address.
            },
            {
                {LR"(public: void __cdecl winrt::event<struct winrt::delegate<> >::operator()<>(void))"},
                &Event_operator_call_Original,
                Event_operator_call_Hook,
            },
#endif
            {
                {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::MaxHeight(double)const )"},
                &TaskbarFrame_MaxHeight_double_Original,
                nullptr,
                true,  // From Windows 11 version 22H2.
            },
            {
                {
                    LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::Height(double)const )",
                    // Windows 11 version 21H2.
                    LR"(public: void __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::Height(double)const )",
                },
                &TaskbarFrame_Height_double_Original,
                TaskbarFrame_Height_double_Hook,
                true,  // Gone in Windows 11 version 24H2.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnGroupingModeChanged(void))"},
                &TaskbarController_OnGroupingModeChanged_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::UpdateFrameHeight(void))"},
                &TaskbarController_UpdateFrameHeight_Original,
                TaskbarController_UpdateFrameHeight_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
                &TaskbarFrame_MeasureOverride_Original,
                TaskbarFrame_MeasureOverride_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::UpdateIsSmallFrame(bool))"},
                &TaskbarFrame_UpdateIsSmallFrame_Original,
                TaskbarFrame_UpdateIsSmallFrame_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: struct winrt::Taskbar::implementation::TaskbarFrameMetrics __cdecl winrt::Taskbar::implementation::TaskbarFrame::GetMetrics(void)const )"},
                &TaskbarFrame_GetMetrics_Original,
                TaskbarFrame_GetMetrics_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateButtonPadding(void))"},
                &TaskListButton_UpdateButtonPadding_Original,
                TaskListButton_UpdateButtonPadding_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::OverlayIcon(struct winrt::Windows::Storage::Streams::IRandomAccessStream const &))"},
                &TaskListButton_OverlayIcon_Original,
                TaskListButton_OverlayIcon_Hook,
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateBadge(void))"},
                &TaskListButton_UpdateBadge_Original,
                TaskListButton_UpdateBadge_Hook,
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateMultiWindowClip(void))"},
                &TaskListButton_UpdateMultiWindowClip_Original,
                TaskListButton_UpdateMultiWindowClip_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::CreateMultiWindowClip(void))"},
                &TaskListButton_CreateMultiWindowClip_Original,
                TaskListButton_CreateMultiWindowClip_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateIconColumnDefinition(void))"},
                &TaskListButton_UpdateIconColumnDefinition_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
                &TaskListButton_UpdateVisualStates_Original,
                TaskListButton_UpdateVisualStates_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Microsoft::Windows::Taskbar::implementation::TaskbarComponentHost::IconHeight(double))"},
                &TaskbarComponentHost_IconHeight_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Microsoft::Windows::Taskbar::implementation::TaskbarComponentHost::UpdateDefaultWidth(void))"},
                &TaskbarComponentHost_UpdateDefaultWidth_Original,
                TaskbarComponentHost_UpdateDefaultWidth_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: double __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::IconHeight(void)const )"},
                &ExperienceToggleButton_IconHeight_get_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::IconHeight(double))"},
                &ExperienceToggleButton_IconHeight_set_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateButtonPadding(void))"},
                &ExperienceToggleButton_UpdateButtonPadding_Original,
                ExperienceToggleButton_UpdateButtonPadding_Hook,
            },
            {
                // Sizes the progress indicator of a taskbar button.
                {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Microsoft::UI::Xaml::Controls::ProgressBar>::Width(double)const )"},
                &ProgressBar_Width_Original,
                ProgressBar_Width_Hook,
                true,  // From Windows 11 version 22H2.
            },
            {
                {LR"(void __cdecl winrt::impl::consume_general<struct winrt::Windows::UI::Xaml::IFrameworkElement,struct winrt::Microsoft::UI::Xaml::Controls::ProgressBar,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &>(struct winrt::Microsoft::UI::Xaml::Controls::ProgressBar const *,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &))"},
                &ProgressBar_SetDouble_Original,
                ProgressBar_SetDouble_Hook,
                true,  // From Taskbar.View.dll 2609.10000.100.6000.
            },
    };
    // On older Taskbar.View.dll versions (before the SystemTray types moved out
    // into SystemTray.dll), these SystemTray symbols live in Taskbar.View.dll
    // itself, so include them in the same hook batch when
    // hookSystemTraySymbolsInline is set.
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooksSystemTray[] = {
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTrayController_GetFrameSize_Original,
            SystemTrayController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2, inlined sometimes.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTraySecondaryController_GetFrameSize_Original,
            SystemTraySecondaryController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_SymbolAddress,
            nullptr,  // Hooked manually, we need the symbol address.
            true,     // Missing in older Windows 11 versions.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Height(double)const )"},
            &SystemTrayFrame_Height_Original,
            SystemTrayFrame_Height_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetStyle(void * *))"},
            &SystemTrayFrame_GetStyle_Original,
            SystemTrayFrame_GetStyle_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetShowDesktopButtonColumnWidth(double *))"},
            &SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original,
            SystemTrayFrame_GetShowDesktopButtonColumnWidth_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::implementation::SystemTrayFrame>::Height(void)const )"},
            &SystemTrayFrame_Height_get_Original,
            SystemTrayFrame_Height_get_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElementOverrides<struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size const &)const )"},
            &FrameworkElementOverrides_MeasureOverride_Original,
            FrameworkElementOverrides_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
    };
    // Alias for the extract_mod_symbols.py script.
    using COMBINED_SH = WindhawkUtils::SYMBOL_HOOK;
    COMBINED_SH allHooks[  //
        ARRAYSIZE(symbolHooks) + ARRAYSIZE(symbolHooksSystemTray)];
    int index = 0;
    for (auto& hook : symbolHooks) {
        allHooks[index++] = std::move(hook);
    }
    if (hookSystemTraySymbolsInline) {
        for (auto& hook : symbolHooksSystemTray) {
            allHooks[index++] = std::move(hook);
        }
    }
    if (!HookSymbolsTai(module, allHooks, index)) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }
    if (TaskListButton_IconHeight_Original) {
        TaskListButton_IconHeight_InitOffsets();
    }
    if (TaskbarComponentHost_IconHeight_Original) {
        TaskbarComponentHost_IconHeight_InitOffsets();
    }
#ifdef _M_ARM64
    if (TaskbarConfiguration_UpdateFrameSize_SymbolAddress) {
        TaskbarConfiguration_UpdateFrameSize_InitOffsets();
        WindhawkUtils::SetFunctionHook(
            TaskbarConfiguration_UpdateFrameSize_SymbolAddress,
            TaskbarConfiguration_UpdateFrameSize_Hook,
            &TaskbarConfiguration_UpdateFrameSize_Original);
    }
#endif
    if (hookSystemTraySymbolsInline &&
        SystemTrayController_UpdateFrameSize_SymbolAddress) {
        SystemTrayController_UpdateFrameSize_InitOffsets();
        WindhawkUtils::SetFunctionHook(
            SystemTrayController_UpdateFrameSize_SymbolAddress,
            SystemTrayController_UpdateFrameSize_Hook,
            &SystemTrayController_UpdateFrameSize_Original);
    }
    if (TaskbarController_OnGroupingModeChanged_Original) {
        TaskbarController_OnGroupingModeChanged_InitOffsets();
WindhawkUtils::SetFunctionHook(
            reinterpret_cast<TaskbarController_OnGroupingModeChanged_t>(
                TaskbarController_OnGroupingModeChanged_Original),
            TaskbarController_OnGroupingModeChanged_Hook,
            &TaskbarController_OnGroupingModeChanged_Hook_Original);
    }
    if (TaskListButton_UpdateIconColumnDefinition_Original) {
        TaskListButton_UpdateIconColumnDefinition_InitOffsets();
    }
    constexpr UINT kDynamicIconScaling = 29785184;
    if (TaskbarConfiguration_GetIconHeightInViewPixels_method_Original &&
        IsOsFeatureEnabled(kDynamicIconScaling).value_or(true)) {
        g_hasDynamicIconScaling = true;
        Wh_Log(L"Dynamic icon scaling is enabled");
    }
    return true;
}
bool HookSearchUxUiDllSymbols(HMODULE module) {
    // SearchUx.UI.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )"},
            &ResourceDictionary_Lookup_SearchUxUi_Original,
            ResourceDictionary_Lookup_SearchUxUi_Hook,
        },
        {
            {LR"(public: void __cdecl winrt::SearchUx::SearchUI::implementation::SearchButtonBase::IconHeight(double))"},
            &SearchButtonBase_IconHeight_Original,
            SearchButtonBase_IconHeight_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(protected: virtual void __cdecl winrt::SearchUx::SearchUI::implementation::SearchButtonBase::UpdateButtonPadding(void))"},
            &SearchButtonBase_UpdateButtonPadding_Original,
            SearchButtonBase_UpdateButtonPadding_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SearchUx::SearchUI::implementation::SearchButtonBase,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SearchButtonBase_MeasureOverride_Original,
            SearchButtonBase_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
    };
    if (!HookSymbolsTai(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }
    return true;
}
bool HookTaskbarDllSymbolsTBIconSize() {
    bool loadedTaskbarDllForHooking = false;
    HMODULE module = GetModuleHandle(L"taskbar.dll");
    if (!module) {
        module = LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        loadedTaskbarDllForHooking = module != nullptr;
    }
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            // Pre-DynamicIconScaling.
            {LR"(void __cdecl IconUtils::GetIconSize(bool,enum IconUtils::IconType,struct tagSIZE *))"},
            &IconUtils_GetIconSize_Original,
            IconUtils_GetIconSize_Hook,
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(public: virtual bool __cdecl IconContainer::IsStorageRecreationRequired(class CCoSimpleArray<unsigned int,4294967294,class CSimpleArrayStandardCompareHelper<unsigned int> > const &,enum IconContainerFlags))"},
            &IconContainer_IsStorageRecreationRequired_Original,
            IconContainer_IsStorageRecreationRequired_Hook,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::GetMinSize(struct HMONITOR__ *,struct tagSIZE *))"},
            &TrayUI_GetMinSize_Original,
            TrayUI_GetMinSize_Hook,
            true,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
            &TaskbarSettings_Size_TaskbarDll_Original,
            TaskbarSettings_Size_TaskbarDll_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(public: virtual unsigned __int64 __cdecl CIconLoadingFunctions::GetClassLongPtrW(struct HWND__ *,int))"},
            &CIconLoadingFunctions_GetClassLongPtrW_Original,
            CIconLoadingFunctions_GetClassLongPtrW_Hook,
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(public: virtual int __cdecl CIconLoadingFunctions::SendMessageCallbackW(struct HWND__ *,unsigned int,unsigned __int64,__int64,void (__cdecl*)(struct HWND__ *,unsigned int,unsigned __int64,__int64),unsigned __int64))"},
            &CIconLoadingFunctions_SendMessageCallbackW_Original,
            CIconLoadingFunctions_SendMessageCallbackW_Hook,
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(static  ShellIconLoaderV2::LoadAsyncIcon$_ResumeCoro$1())"},
            &ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original,
            ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl TrayUI::_StuckTrayChange(void))"},
            &TrayUI__StuckTrayChange_Original,
        },
        {
            {LR"(public: void __cdecl TrayUI::_HandleSettingChange(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &TrayUI__HandleSettingChange_Original,
            TrayUI__HandleSettingChange_Hook,
        },
    };
if (!HookSymbolsTai(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed");
        if (loadedTaskbarDllForHooking) {
            FreeLibrary(module);
        }
        return false;
    }
    return true;
}
VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;
    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }
    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }
    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}
HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}
HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604.8002.200.6000, the SystemTray
            // types moved out of Taskbar.View.dll into SystemTray.dll, so don't
            // treat Taskbar.View.dll as the host at this version and above.
            VS_FIXEDFILEINFO* fixedFileInfo =
                GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}
HMODULE GetSearchUxUiModuleHandle() {
    return GetModuleHandle(L"SearchUx.UI.dll");
}
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module) {
        return module;
    }
    // SystemTray.dll - skipped here when the resolved module is actually an
    // older Taskbar.View.dll (the block below hooks both in a single batch).
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        module != GetTaskbarViewModuleHandle() &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);
        RunModuleHooksTai([module] { return HookSystemTraySymbols(module); });
    }
    if (!g_taskbarViewDllLoadedTBIconSize && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoadedTBIconSize.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);
        // If SystemTray.dll wasn't loaded above and this Taskbar.View.dll is an
        // older version that hosts SystemTray symbols inline, hook them in the
        // same batch.
        bool hookSystemTraySymbolsInline =
            !g_systemTrayModuleHooked &&
            GetSystemTrayModuleHandle() == module &&
            !g_systemTrayModuleHooked.exchange(true);
        RunModuleHooksTai([module, hookSystemTraySymbolsInline] {
            return HookTaskbarViewDllSymbols(module, hookSystemTraySymbolsInline);
        });
    }
    if (!g_searchUxUiDllLoaded && GetSearchUxUiModuleHandle() == module &&
        !g_searchUxUiDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);
        RunModuleHooksTai([module] { return HookSearchUxUiDllSymbols(module); });
    }
    HandleLoadedModuleIfTaskbarView(module, lpLibFileName);
    return module;
}
BOOL Wh_ModInitTBIconSize() {
    LoadSettingsTBIconSize();
    if (!HookTaskbarDllSymbolsTBIconSize()) {
        return FALSE;
    }
    bool delayLoadingNeeded = false;
    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        // For older Taskbar.View.dll builds the resolved module is the same
        // Taskbar.View.dll handle - in that case, defer hooking SystemTray
        // symbols until HookTaskbarViewDllSymbols runs below so it can do them
        // in a single HookSymbols batch.
        if (systemTrayModule != GetTaskbarViewModuleHandle()) {
            g_systemTrayModuleHooked = true;
            if (!HookSystemTraySymbols(systemTrayModule)) {
                return FALSE;
            }
        }
    }
    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoadedTBIconSize = true;
        bool hookSystemTraySymbolsInline =
            !g_systemTrayModuleHooked &&
            GetSystemTrayModuleHandle() == taskbarViewModule;
        if (hookSystemTraySymbolsInline) {
            g_systemTrayModuleHooked = true;
        }
        if (!HookTaskbarViewDllSymbols(taskbarViewModule,
                                       hookSystemTraySymbolsInline)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Taskbar view module not loaded yet");
        delayLoadingNeeded = true;
    }
    // SystemTray.dll may load after Taskbar.View.dll on newer Windows 11
    // builds, so make sure the LoadLibraryExW hook is installed to catch it.
    if (!g_systemTrayModuleHooked) {
        delayLoadingNeeded = true;
    }
    if (HMODULE searchUxUiModule = GetSearchUxUiModuleHandle()) {
        g_searchUxUiDllLoaded = true;
        if (!HookSearchUxUiDllSymbols(searchUxUiModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Search UX UI module not loaded yet");
        delayLoadingNeeded = true;
    }
    if (delayLoadingNeeded) {
        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }
    WindhawkUtils::SetFunctionHook(SHAppBarMessage, SHAppBarMessage_Hook,
                                   &SHAppBarMessage_Original);
    WindhawkUtils::SetFunctionHook(SendMessageTimeoutW,
                                   SendMessageTimeoutW_Hook,
                                   &SendMessageTimeoutW_Original);
    return TRUE;
}
void Wh_ModAfterInitTBIconSize() {
    if (!g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (systemTrayModule != GetTaskbarViewModuleHandle() &&
                !g_systemTrayModuleHooked.exchange(true)) {
                Wh_Log(L"Got system tray module");
                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }
    if (!g_taskbarViewDllLoadedTBIconSize) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoadedTBIconSize.exchange(true)) {
                Wh_Log(L"Got Taskbar.View.dll");
                bool hookSystemTraySymbolsInline =
                    !g_systemTrayModuleHooked &&
                    GetSystemTrayModuleHandle() == taskbarViewModule &&
                    !g_systemTrayModuleHooked.exchange(true);
                if (HookTaskbarViewDllSymbols(taskbarViewModule,
                                              hookSystemTraySymbolsInline)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }
    if (!g_searchUxUiDllLoaded) {
        if (HMODULE searchUxUiModule = GetSearchUxUiModuleHandle()) {
            if (!g_searchUxUiDllLoaded.exchange(true)) {
                Wh_Log(L"Got SearchUx.UI.dll");
                if (HookSearchUxUiDllSymbols(searchUxUiModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }
    Wh_Log(L"Deferring taskbar icon size settings until delayed initial apply");
}
void Wh_ModBeforeUninitTBIconSize() {
    g_unloading = true;
    ApplySettingsTBIconSize(g_originalTaskbarHeight ? g_originalTaskbarHeight : kSystemMediumTaskbarButtonSize);
}
void Wh_ModUninitTBIconSize() {
    if (!WaitForConditionWithTimeout(
        [] { return g_hookCallCounter.load() <= 0; },
        kHookDrainTimeoutMs,
        kHookDrainPollIntervalMs)) {
    Wh_Log(L"Timed out waiting for taskbar icon size hooks to drain");
}
}
void Wh_ModSettingsChangedTBIconSize() {
const int oldTaskbarButtonWidth = g_settings_tbiconsize.taskbarButtonWidth;
    const int oldSmallTaskbarButtonWidth = g_settings_tbiconsize.taskbarButtonWidthSmall;
LoadSettingsTBIconSize();
if (!g_unloading &&
        ((oldTaskbarButtonWidth > 0 && oldTaskbarButtonWidth != g_settings_tbiconsize.taskbarButtonWidth) ||
         (oldSmallTaskbarButtonWidth > 0 && oldSmallTaskbarButtonWidth != g_settings_tbiconsize.taskbarButtonWidthSmall))) {
        RequestTaskbarButtonSizeRelayout();
    }
    ApplySettingsTBIconSize(g_settings_tbiconsize.taskbarHeight);
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////       _______..___________.     ___      .______      .___________..______    __    __  .___________..___________.  ______   .__   __. .______     ______        _______. __  .___________. __    ______   .__   __.   ////
////      /       ||           |    /   \     |   _  \     |           ||   _  \  |  |  |  | |           ||           | /  __  \  |  \ |  | |   _  \   /  __  \      /       ||  | |           ||  |  /  __  \  |  \ |  |   ////
////     |   (----``---|  |----`   /  ^  \    |  |_)  |    `---|  |----`|  |_)  | |  |  |  | `---|  |----``---|  |----`|  |  |  | |   \|  | |  |_)  | |  |  |  |    |   (----`|  | `---|  |----`|  | |  |  |  | |   \|  |   ////
////      \   \        |  |       /  /_\  \   |      /         |  |     |   _  <  |  |  |  |     |  |         |  |     |  |  |  | |  . `  | |   ___/  |  |  |  |     \   \    |  |     |  |     |  | |  |  |  | |  . `  |   ////
////  .----)   |       |  |      /  _____  \  |  |\  \----.    |  |     |  |_)  | |  `--'  |     |  |         |  |     |  `--'  | |  |\   | |  |      |  `--'  | .----)   |   |  |     |  |     |  | |  `--'  | |  |\   |   ////
////  |_______/        |__|     /__/     \__\ | _| `._____|    |__|     |______/   \______/      |__|         |__|      \______/  |__| \__| | _|       \______/  |_______/    |__|     |__|     |__|  \______/  |__| \__|   ////
////                                                                                                                                                                                                                        ////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool ApplyStyle(FrameworkElement const& element, std::wstring monitorName);
bool InitializeDebounce();
DispatcherTimer debounceTimer{nullptr};
#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <functional>
#include <limits>
#include <optional>
#include <string>
#include <dwmapi.h>
#include <roapi.h>
#include <winstring.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>
// The taskbar items live in a WinUI 2 (MUX) ItemsRepeater built on top of
// system XAML. Pull in its projection to enumerate only the realized items
// (ItemsSourceView / TryGetElement), excluding virtualized cache items.
#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>
using namespace winrt::Windows::UI::Xaml;
struct {
    bool otherSystemButtonsOnTheLeft;
    bool startMenuOnTheLeft;
    bool searchMenuPositionInAllCases;
    bool MoveFlyoutNotificationCenter=true;
} g_settings_startbuttonposition;
enum class Target {
    Explorer,
    StartMenuExperienceHost,
};
Target g_target;
std::atomic<bool> g_taskbarViewDllLoadedStartButtonPosition;
thread_local bool g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride;
thread_local bool g_inShowStartButtonContextMenu;
// The search menu window moved by the mod, or null.
HWND g_searchMenuWnd, g_startMenuWnd;
// The search menu's x before it was moved, or y with a vertical taskbar.
int g_searchMenuOriginalPos, g_startMenuOriginalWidth;
bool g_searchMenuVertical;
HMONITOR g_searchMenuMonitor;
// Enumerates the realized children of an ItemsRepeater by index. Unlike walking
// the visual tree (EnumChildElements), this excludes virtualized cache items,
// which aren't part of the live layout. Returns the first child for which the
// callback returns true, or nullptr.
FrameworkElement EnumRepeaterChildElements(
    FrameworkElement repeaterElement,
    std::function<bool(FrameworkElement)> enumCallback) {
    auto repeater =
        repeaterElement
            .try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    if (!repeater) {
        Wh_Log(L"Not an ItemsRepeater");
        return nullptr;
    }
    auto itemsSourceView = repeater.ItemsSourceView();
    int count = itemsSourceView ? itemsSourceView.Count() : 0;
    for (int index = 0; index < count; index++) {
        auto element = repeater.TryGetElement(index);
        if (!element) {
            // Not realized (virtualized away).
            continue;
        }
        auto child = element.try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (enumCallback(child)) {
            return child;
        }
    }
    return nullptr;
}
// Taskbar items are laid out left to right, or top to bottom on a vertical
// taskbar, where "left" means the top. The helpers below work along that axis:
// an item's extent is its size along it, and its leading and trailing margins
// are the ones before and after it.
// The taskbar frame's root grid has a visual state for the side the taskbar is
// docked to. Builds without the vertical taskbar may not set a current state.
bool IsVerticalTaskbar(FrameworkElement taskbarFrameRepeater) {
    auto rootGrid = Media::VisualTreeHelper::GetParent(taskbarFrameRepeater)
                        .try_as<FrameworkElement>();
    if (!rootGrid) {
        return false;
    }
    for (const auto& group :
         VisualStateManager::GetVisualStateGroups(rootGrid)) {
        if (group.Name() == L"DockingStates") {
            auto currentState = group.CurrentState();
            if (!currentState) {
                return false;
            }
            auto name = currentState.Name();
            return name == L"DockedLeft" || name == L"DockedRight";
        }
    }
    return false;
}
double& LeadingMargin(Thickness& margin, bool vertical) {
    return vertical ? margin.Top : margin.Left;
}
double& TrailingMargin(Thickness& margin, bool vertical) {
    return vertical ? margin.Bottom : margin.Right;
}
// The taskbar system buttons that the mod can pin to the left.
enum class SystemButton {
    None,
    Start,
    Widgets,
    Search,
    TaskView,
};
// Number of SystemButton values, for sizing arrays indexed by SystemButton.
constexpr size_t kSystemButtonCount =
    static_cast<size_t>(SystemButton::TaskView) + 1;
// The left-to-right order of the pinned cluster: start, search, task view,
// widgets. Returns -1 for items that aren't part of the cluster.
int SystemButtonClusterRank(SystemButton button) {
    switch (button) {
        case SystemButton::None:
            return -1;
        case SystemButton::Start:
            return 0;
        case SystemButton::Search:
            return 1;
        case SystemButton::TaskView:
            return 2;
        case SystemButton::Widgets:
            return 3;
    }
}
SystemButton IdentifySystemButton(FrameworkElement element) {
    auto className = winrt::get_class_name(element);
    if (className == L"Taskbar.ExperienceToggleButton") {
        auto automationId =
            Automation::AutomationProperties::GetAutomationId(element);
        if (automationId == L"StartButton") {
            return SystemButton::Start;
        }
        if (automationId == L"TaskViewButton") {
            return SystemButton::TaskView;
        }
    } else if (className == L"Taskbar.AugmentedEntryPointButton") {
        if (element.Name() == L"AugmentedEntryPointButton") {
            return SystemButton::Widgets;
        }
    } else if (className == L"Taskbar.TaskbarExtensionElement") {
        // On newer builds, the system tray is an extension element too.
        auto contentControl = element.try_as<Controls::ContentControl>();
        auto content = contentControl ? contentControl.Content() : nullptr;
        if (!content) {
            return SystemButton::None;
        }
        // The second is the search button of the WinUI 3 search app.
        auto contentClassName = winrt::get_class_name(content);
        if (contentClassName == L"SearchUx.SearchUI.SearchButtonControl" ||
            contentClassName == L"ComposerTaskbarUX.SystemComposerEntryButton") {
            return SystemButton::Search;
        }
    }
    return SystemButton::None;
}
// Whether the given button belongs to the left-pinned cluster: the start button
// always, plus the search and task view buttons when the option is on. The
// widgets button is pinned separately and isn't part of this set.
bool IsPinnedClusterButton(SystemButton button) {
    if (button == SystemButton::Start) {
        return true;
    }
    return g_settings_startbuttonposition.otherSystemButtonsOnTheLeft &&
           (button == SystemButton::Search || button == SystemButton::TaskView);
}
// The extent a cluster button takes up when it's not collapsed. The actual size
// can't be used: it includes the collapse margin (-extent), so it never drops
// below it and grows on every layout pass. The content child's DesiredSize
// doesn't depend on the button's own margin.
double GetClusterButtonExtent(FrameworkElement element, bool vertical) {
    if (Media::VisualTreeHelper::GetChildrenCount(element) > 0) {
        auto child = Media::VisualTreeHelper::GetChild(element, 0)
                         .try_as<FrameworkElement>();
        if (child) {
            auto size = child.DesiredSize();
            return vertical ? size.Height : size.Width;
        }
    }
    return vertical ? element.ActualHeight() : element.ActualWidth();
}
// The offset at which a pinned cluster button goes: the summed extents of the
// pinned buttons before it in cluster order (start at 0, then search, task
// view, widgets), so it's independent of the order the layout arranges its
// children in.
double ComputePinnedSystemButtonOffset(FrameworkElement taskbarFrameRepeater,
                                       SystemButton target,
                                       bool vertical) {
    int targetRank = SystemButtonClusterRank(target);
    if (targetRank <= 0) {
        return 0;
    }
    double offset = 0;
    EnumRepeaterChildElements(
        taskbarFrameRepeater,
        [&offset, targetRank, vertical](FrameworkElement child) {
            SystemButton button = IdentifySystemButton(child);
            int childRank = SystemButtonClusterRank(button);
            if (childRank >= 0 && childRank < targetRank &&
                IsPinnedClusterButton(button)) {
                offset += GetClusterButtonExtent(child, vertical);
            }
            return false;
        });
    return offset;
}
// Whether the widgets button is where Windows pins it when the taskbar items
// are centered: at the leading edge, so that its offset is just its margin.
bool IsWidgetsButtonPinned(FrameworkElement element) {
    auto margin = element.Margin();
    auto offset = element.ActualOffset();
    return offset.x == margin.Left && offset.y == margin.Top;
}
// Last GetTickCount64() at which each pinned button was collapsed, to throttle
// collapses (see UpdatePinnedSystemButtonMargin). Indexed by SystemButton.
ULONGLONG g_lastButtonCollapseTick[kSystemButtonCount];
// Keeps the pinned cluster (start, plus search and task view when the option is
// on) from overlapping the centered group: a button collapses out of the layout
// when there's room and expands to reserve its extent when crowded. Expansions
// are throttled (see below) to avoid oscillation. Runs on the taskbar thread.
void UpdatePinnedSystemButtonMargin(FrameworkElement element) {
    SystemButton self = IdentifySystemButton(element);
    if (g_unloading || !IsPinnedClusterButton(self)) {
        // Unloading, or the option was turned off after this was scheduled;
        // ApplyStyle restores the margins.
        return;
    }
    auto taskbarFrameRepeater =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (!taskbarFrameRepeater) {
        return;
    }
    bool vertical = IsVerticalTaskbar(taskbarFrameRepeater);
    // Measure the pinned set's total extent and the nearest centered item.
    double pinnedExtent = 0;
    double centeredStart = std::numeric_limits<double>::infinity();
    EnumRepeaterChildElements(
        taskbarFrameRepeater, [&](FrameworkElement child) {
            SystemButton button = IdentifySystemButton(child);
            if (IsPinnedClusterButton(button)) {
                pinnedExtent += GetClusterButtonExtent(child, vertical);
            } else if (button != SystemButton::Widgets) {
                auto offset = child.ActualOffset();
                float start = vertical ? offset.y : offset.x;
                if (start >= 0 && start < centeredStart) {
                    centeredStart = start;
                }
            }
            return false;
        });
    Thickness margin = element.Margin();
    double& trailingMargin = TrailingMargin(margin, vertical);
    double extent = GetClusterButtonExtent(element, vertical);
    double newTrailingMargin;
    if (centeredStart < pinnedExtent) {
        newTrailingMargin = 0;  // expand: reserve this button's extent
    } else if (trailingMargin != 0 || centeredStart > pinnedExtent + extent) {
        // collapse out of the group, once there's room for this button's
        // extent to spare
        newTrailingMargin = -extent;
    } else {
        return;  // already collapsed and not crowded
    }
    if (trailingMargin == newTrailingMargin) {
        return;
    }
    if (newTrailingMargin < trailingMargin) {
        // Collapsing gives up this button's reserved extent and shifts the
        // centered group back, which can immediately make expanding look right
        // again. Throttle collapses to at most once a second per button so it
        // settles in the expanded (non-overlapping) state instead of
        // oscillating.
        ULONGLONG now = GetTickCount64();
        ULONGLONG* lastCollapse =
            &g_lastButtonCollapseTick[static_cast<int>(self)];
        if (now - *lastCollapse < 1000) {
            return;
        }
        *lastCollapse = now;
    }
    trailingMargin = newTrailingMargin;
    element.Margin(margin);
}
// Collapses a pinned cluster button (the start button always, plus the search
// and task view buttons when the option is on) out of the centered group;
// IIUIElement_Arrange_Hook_StartButtonPosition positions it. Buttons that aren't pinned, and
// everything while unloading, are restored to the centered group. Runs on the
// taskbar thread.
void ApplyClusterButtonCollapse(FrameworkElement element) {
    SystemButton systemButton = IdentifySystemButton(element);
    if (systemButton != SystemButton::Start &&
        systemButton != SystemButton::Search &&
        systemButton != SystemButton::TaskView) {
        return;
    }
    auto taskbarFrameRepeater =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (!taskbarFrameRepeater) {
        return;
    }
    bool vertical = IsVerticalTaskbar(taskbarFrameRepeater);
    Thickness margin = element.Margin();
    Thickness newMargin = margin;
    // Restore only the collapse applied by the mod. Check both axes, since
    // the taskbar orientation can change.
    newMargin.Right = std::max(newMargin.Right, 0.0);
    newMargin.Bottom = std::max(newMargin.Bottom, 0.0);
    if (IsPinnedClusterButton(systemButton) && !g_unloading) {
        TrailingMargin(newMargin, vertical) =
            -GetClusterButtonExtent(element, vertical);
    }
    if (newMargin == margin) {
        return;
    }
    Wh_Log(
        L"Collapsing system button %d: margin.Right=%.1f, margin.Bottom=%.1f",
        (int)systemButton, newMargin.Right, newMargin.Bottom);
    element.Margin(newMargin);
}
// Pins the widgets button after the start button (or the whole cluster, when
// the option is on) via its leading margin, or restores it while unloading.
// Windows pins it at the leading edge where the start button goes, so it always
// needs nudging. Runs on the taskbar thread.
void ApplyWidgetMargin(FrameworkElement element) {
    auto taskbarFrameRepeater =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (!taskbarFrameRepeater) {
        return;
    }
    bool vertical = IsVerticalTaskbar(taskbarFrameRepeater);
    double leadingMargin = g_unloading ? 0
                                       : ComputePinnedSystemButtonOffset(
                                             taskbarFrameRepeater,
                                             SystemButton::Widgets, vertical);
    Thickness margin = element.Margin();
    Thickness newMargin = margin;
    // Clear the margin applied for the other taskbar orientation.
    LeadingMargin(newMargin, !vertical) = 0;
    LeadingMargin(newMargin, vertical) = leadingMargin;
    if (newMargin != margin) {
        element.Margin(newMargin);
    }
}
// Runs one of the margin updaters on the taskbar thread, deferred off the
// current layout pass (changing margins during arrange would re-enter layout).
void ScheduleOnTaskbarThread(FrameworkElement element,
                             void (*func)(FrameworkElement)) {
    element.Dispatcher().TryRunAsync(
        winrt::Windows::UI::Core::CoreDispatcherPriority::High,
        [element, func]() { func(element); });
}
bool ApplyStyle(XamlRoot xamlRoot) {if(true)return false;
    FrameworkElement xamlRootContent =
        xamlRoot.Content().try_as<FrameworkElement>();
    FrameworkElement taskbarFrameRepeater = nullptr;
    // On newer builds, the XAML root content is the taskbar frame itself.
    FrameworkElement child = xamlRootContent;
    if (child && winrt::get_class_name(child) != L"Taskbar.TaskbarFrame") {
        child = FindChildByClassName(child, L"Taskbar.TaskbarFrame");
    }
    if (child && (child = FindChildByName(child, L"RootGrid")) &&
        (child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        taskbarFrameRepeater = child;
    }
    if (!taskbarFrameRepeater) {
        return false;
    }
    auto widgetElement = EnumRepeaterChildElements(
        taskbarFrameRepeater, [](FrameworkElement child) {
            return IdentifySystemButton(child) == SystemButton::Widgets &&
                   IsWidgetsButtonPinned(child);
        });
    if (widgetElement) {
        ApplyWidgetMargin(widgetElement);
    }
    EnumRepeaterChildElements(taskbarFrameRepeater, [](FrameworkElement child) {
        ApplyClusterButtonCollapse(child);
        return false;
    });
    return true;
}
void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
void* TaskbarHost_FrameHeight_Original;
using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;
using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;
XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }
    size_t taskbarElementIUnknownOffset = 0x10;
#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#else
#error "Unsupported architecture"
#endif
    if (!taskbarHostSharedPtr[0]) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
        return nullptr;
    }
    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);
    if (!taskbarElementIUnknown) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
        return nullptr;
    }
    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));
    XamlRoot result = nullptr;
    try {
        result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;
    } catch (...) {
    }
    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    return result;
}
XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }
    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand) {
        return nullptr;
    }
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }
        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }
    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}
XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hTaskSwWnd =
        (HWND)FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }
    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand) {
        return nullptr;
    }
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CSecondaryTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }
        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }
    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                               taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}
using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);
bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };
    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }
    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }
    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }
    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);
    UnhookWindowsHookEx(hook);
    return true;
}
void ApplySettingsFromTaskbarThread() {
    Wh_Log(L"Applying settings");
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }
            XamlRoot xamlRoot = nullptr;
            if (_wcsicmp(szClassName, L"Shell_TrayWnd") == 0) {
                xamlRoot = GetTaskbarXamlRoot(hWnd);
            } else if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0) {
                xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
            } else {
                return TRUE;
            }
            if (!xamlRoot) {
                Wh_Log(L"Getting XamlRoot failed");
                return TRUE;
            }
            // Fork addition: this runs inside an EnumThreadWindows callback, where an
// escaping exception takes Explorer down, and XAML calls throw while a taskbar
// is being torn down in a display change.
try {
const auto xamlRootContent = xamlRoot.Content().try_as<FrameworkElement>();
if (!xamlRootContent) {
    Wh_Log(L"XamlRoot content is null");
    return TRUE;
}
auto dispatcher = xamlRootContent.Dispatcher();
if (!dispatcher) {
    Wh_Log(L"XamlRoot content dispatcher is null");
    return TRUE;
}
// Fork addition: see GetTaskbarMonitorTai.
std::wstring monitorName = GetMonitorName(GetTaskbarMonitorTai(hWnd));
// Fork addition: in the middle of a display change Windows can report the
// "WinDisc" placeholder display, which is never drawn on. Styling a taskbar
// against it would only file its state under that name.
if (_wcsicmp(monitorName.c_str(), L"WinDisc") == 0) {
    Wh_Log(L"Skipping taskbar on the WinDisc placeholder display");
    return TRUE;
}
// Fork addition: see RepairSecondaryTaskbarIslandTai.
RepairSecondaryTaskbarIslandTai(hWnd, monitorName);
auto applyOnDispatcher = [xamlRootContent, monitorName, hWnd]() {
    // Fork addition: see g_applyStyleTaskbarWindowTai.
    g_applyStyleTaskbarWindowTai = hWnd;
    if (!ApplyStyle(xamlRootContent, monitorName)) {
        Wh_Log(L"ApplyStyles failed");
    }
    g_applyStyleTaskbarWindowTai = nullptr;
};
if (dispatcher.HasThreadAccess()) {
    applyOnDispatcher();
} else if (!g_unloading) {
    auto priority = winrt::Windows::UI::Core::CoreDispatcherPriority::Low;
    int highPriorityPasses = g_high_priority_dispatch_passes.load();
    while (highPriorityPasses > 0) {
        if (g_high_priority_dispatch_passes.compare_exchange_weak(
                highPriorityPasses, highPriorityPasses - 1)) {
            priority = winrt::Windows::UI::Core::CoreDispatcherPriority::High;
            break;
        }
    }
    dispatcher.TryRunAsync(priority, applyOnDispatcher);
}
} catch (...) {
    Wh_Log(L"Styling a taskbar failed: %08X", winrt::to_hresult());
}
            return TRUE;
        },
        0);
}
void ApplySettingsStartButtonPosition(HWND hTaskbarWnd) {
    if (hTaskbarWnd && IsWindow(hTaskbarWnd)) {
        RunFromWindowThread(
            hTaskbarWnd, [](void* pParam) { ApplySettingsFromTaskbarThread(); }, 0);
    }
}
using IUIElement_Arrange_t =
    HRESULT(WINAPI*)(void* pThis, winrt::Windows::Foundation::Rect rect);
IUIElement_Arrange_t IUIElement_Arrange_Original;
HRESULT WINAPI IIUIElement_Arrange_Hook_StartButtonPosition(void* pThis,
                                       winrt::Windows::Foundation::Rect rect) {
    auto original = [=] { return IUIElement_Arrange_Original(pThis, rect); };
if(true)return original();
    if (!g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride || g_unloading) {
        return original();
    }
    FrameworkElement element = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(element));
    if (!element) {
        return original();
    }
    SystemButton systemButton = IdentifySystemButton(element);
    // The widgets button needs repositioning whether or not the option is on,
    // so handle it before the pinned-cluster check below.
    if (systemButton == SystemButton::Widgets) {
        ScheduleOnTaskbarThread(element, ApplyWidgetMargin);
        return original();
    }
    // The pinned cluster (the start button, plus search and task view when the
    // option is on) is moved to the left below. Everything else (the app
    // buttons) is left alone.
    if (!IsPinnedClusterButton(systemButton)) {
        return original();
    }
    auto taskbarFrameRepeater =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (!taskbarFrameRepeater) {
        return original();
    }
    bool vertical = IsVerticalTaskbar(taskbarFrameRepeater);
    // A collapse along the other axis is left over from before the taskbar
    // orientation changed.
    Thickness margin = element.Margin();
    if (TrailingMargin(margin, !vertical) < 0) {
        ScheduleOnTaskbarThread(element, ApplyClusterButtonCollapse);
    }
    // Find the widgets button at its left-pinned position. When present, it
    // sits right of the start button (or cluster) and anchors it against the
    // centered group.
    auto widgetElement = EnumRepeaterChildElements(
        taskbarFrameRepeater, [](FrameworkElement child) {
            return IdentifySystemButton(child) == SystemButton::Widgets &&
                   IsWidgetsButtonPinned(child);
        });
    // Without that anchor, adjust the margin so the start button (or cluster)
    // doesn't overlap the centered group.
    if (!widgetElement) {
        ScheduleOnTaskbarThread(element, UpdatePinnedSystemButtonMargin);
    }
    // Pin it to the left in cluster order: the start button gets offset 0,
    // then search, then task view.
    double offset = ComputePinnedSystemButtonOffset(taskbarFrameRepeater,
                                                    systemButton, vertical);
    Wh_Log(L"Pinning system button %d to %s=%.1f", (int)systemButton,
           vertical ? L"y" : L"x", offset);
    winrt::Windows::Foundation::Rect newRect = rect;
    if (vertical) {
        newRect.Y = offset;
    } else {
        newRect.X = offset;
    }
    return IUIElement_Arrange_Original(pThis, newRect);
}
// The layout of MSVC's std::vector, which the mod's own STL may not match.
struct MsvcRectVector {
    winrt::Windows::Foundation::Rect* first;
    winrt::Windows::Foundation::Rect* last;
    winrt::Windows::Foundation::Rect* end;
};
// The per-item bounds recorded by the taskbar layout, which the taskbar reports
// to the shell, e.g. to anchor the search flyout to the search box. Depending
// on the Windows version, they're the layout slots rather than where the items
// were arranged, so the pinned buttons get their arranged bounds.
using TaskbarFrame_ChildItemBounds_t = MsvcRectVector*(WINAPI*)(void* pThis);
TaskbarFrame_ChildItemBounds_t TaskbarFrame_ChildItemBounds_Original;
MsvcRectVector* WINAPI TaskbarFrame_ChildItemBounds_Hook(void* pThis) {
    MsvcRectVector* bounds = TaskbarFrame_ChildItemBounds_Original(pThis);
    if (g_unloading) {
        return bounds;
    }
    FrameworkElement taskbarFrame = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarFrame));
    if (!taskbarFrame) {
        return bounds;
    }
    FrameworkElement child = taskbarFrame;
    if (!(child = FindChildByName(child, L"RootGrid")) ||
        !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return bounds;
    }
    auto repeater =
        child.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    if (!repeater) {
        return bounds;
    }
    // The bounds are indexed by item index.
    int count = static_cast<int>(bounds->last - bounds->first);
    for (int index = 0; index < count; index++) {
        auto element = repeater.TryGetElement(index).try_as<FrameworkElement>();
        if (!element || !IsPinnedClusterButton(IdentifySystemButton(element))) {
            continue;
        }
        auto offset = element.ActualOffset();
        auto size = element.ActualSize();
        bounds->first[index] = {offset.x, offset.y, size.x, size.y};
    }
    return bounds;
}
using TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_t =
    HRESULT(WINAPI*)(void* pThis,
                     void* context,
                     winrt::Windows::Foundation::Size size,
                     winrt::Windows::Foundation::Size* resultSize);
TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_t
    TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Original;
HRESULT WINAPI TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Hook(
    void* pThis,
    void* context,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    [[maybe_unused]] static bool hooked = [] {
        Shapes::Rectangle rectangle;
        IUIElement element = rectangle;
        void** vtable = *(void***)winrt::get_abi(element);
        auto arrange = (IUIElement_Arrange_t)vtable[92];
        WindhawkUtils::SetFunctionHook(arrange, IIUIElement_Arrange_Hook_StartButtonPosition,
                                       &IUIElement_Arrange_Original);
        Wh_ApplyHookOperations();
        return true;
    }();
    // Arrange can be nested.
    bool prev = g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride;
    g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride = true;
    HRESULT ret = TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Original(
        pThis, context, size, resultSize);
    g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride = prev;
    return ret;
}
using ExperienceToggleButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
// The start button context menu is centered over the start button or aligned to
// its leading edge depending on the taskbar alignment (TaskbarFrame's
// Alignment, where Left=0 and Center=1). Both the placement mode and the anchor
// position are derived from it. With the start button forced to the left, the
// menu should align to the button's leading edge, so report left alignment
// while the menu is being shown, letting the taskbar's own left-alignment code
// position the menu.
using TaskbarFrame_get_Alignment_t = HRESULT(WINAPI*)(void* pThis,
                                                      int* alignment);
TaskbarFrame_get_Alignment_t TaskbarFrame_get_Alignment_Original;
HRESULT WINAPI TaskbarFrame_get_Alignment_Hook(void* pThis, int* alignment) {
    HRESULT hr = TaskbarFrame_get_Alignment_Original(pThis, alignment);
    if (SUCCEEDED(hr) && !g_unloading && g_settings_startbuttonposition.startMenuOnTheLeft &&
        g_inShowStartButtonContextMenu) {
        *alignment = 0;  // TaskbarAlignment::Left
    }
    return hr;
}
// The alignment above is read while the context menu coroutine resumes (after
// the menu items are fetched asynchronously), not during the initial call, so
// bracket the override around the whole resume.
using ShowStartButtonContextMenuResumeCoro_t = void(WINAPI*)(void* coroFrame);
ShowStartButtonContextMenuResumeCoro_t
    ShowStartButtonContextMenuResumeCoro_Original;
void WINAPI ShowStartButtonContextMenuResumeCoro_Hook(void* coroFrame) {
    bool prev = g_inShowStartButtonContextMenu;
    g_inShowStartButtonContextMenu = true;
    ShowStartButtonContextMenuResumeCoro_Original(coroFrame);
    g_inShowStartButtonContextMenu = prev;
}
bool IsTaskbarGeometryMessage(UINT msg) {
  switch (msg) {
    case WM_SIZE:
    case WM_WINDOWPOSCHANGED:
    case WM_SETTINGCHANGE:
    case WM_DISPLAYCHANGE:
    case WM_DPICHANGED:
      return true;
    default:
      return false;
  }
}
using TrayUI__Hide_t = void(WINAPI*)(void* pThis);
TrayUI__Hide_t TrayUI__Hide_Original;
void WINAPI TrayUI__Hide_Hook(void* pThis) {
  if (TrayUI__Hide_Original) {
    TrayUI__Hide_Original(pThis);
  }
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CSecondaryTray__AutoHide_t = void(WINAPI*)(void* pThis, bool param1);
CSecondaryTray__AutoHide_t CSecondaryTray__AutoHide_Original;
void WINAPI CSecondaryTray__AutoHide_Hook(void* pThis, bool param1) {
  if (CSecondaryTray__AutoHide_Original) {
    CSecondaryTray__AutoHide_Original(pThis, param1);
  }
  ApplySettingsFromTaskbarThreadIfRequired();
}
#ifndef HSHELL_GETMINRECT
#define HSHELL_GETMINRECT 5
#endif
static UINT g_shellHookMessageTai = 0;
static bool TryCorrectShellHookMinRectMessageTai(UINT Msg, WPARAM wParam, LPARAM lParam);
static void CutAutoHideRectToIslandTai(UINT Msg, WPARAM wParam, LPARAM lParam);
static bool HandleTaskbarPassMessageTai(HWND taskbarWindow, UINT Msg, WPARAM wParam);
static bool HandleAutoHideCollisionTai(HWND taskbarWindow, UINT Msg, WPARAM wParam);
using TrayUI_WndProc_t = LRESULT(WINAPI*)(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam, bool* flag);
TrayUI_WndProc_t TrayUI_WndProc_Original;
LRESULT WINAPI TrayUI_WndProc_Hook(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam, bool* flag) {
  RecordTaskbarInvocationMonitorTai(hWnd, Msg);
  // Fork addition: see HandleAutoHideCollisionTai.
  if (HandleAutoHideCollisionTai(hWnd, Msg, wParam)) {
    // Windows sets this to true for a message that is left to handle.
    if (flag) {
      *flag = false;
    }
    return 0;
  }
  LRESULT ret = TrayUI_WndProc_Original
      ? TrayUI_WndProc_Original(pThis, hWnd, Msg, wParam, lParam, flag)
      : 0;
  // Fork addition: see RequestTaskbarPassTai.
  if (HandleTaskbarPassMessageTai(hWnd, Msg, wParam)) {
    return ret;
  }
  // Fork addition: see TaskbarIslandTai.
  CutAutoHideRectToIslandTai(Msg, wParam, lParam);
    if (TryCorrectShellHookMinRectMessageTai(Msg, wParam, lParam)) {
        return ret;
      }
  if (IsTaskbarGeometryMessage(Msg)) {
    ApplySettingsFromTaskbarThreadGeometryChanged();
  } else {
    ApplySettingsFromTaskbarThreadIfRequired();
  }
  return ret;
}
using CSecondaryTray_v_WndProc_t = LRESULT(WINAPI*)(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
CSecondaryTray_v_WndProc_t CSecondaryTray_v_WndProc_Original;
LRESULT WINAPI CSecondaryTray_v_WndProc_Hook(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
  RecordTaskbarInvocationMonitorTai(hWnd, Msg);
  LRESULT ret = CSecondaryTray_v_WndProc_Original
      ? CSecondaryTray_v_WndProc_Original(pThis, hWnd, Msg, wParam, lParam)
      : 0;
  // Fork addition: see RequestTaskbarPassTai.
  if (HandleTaskbarPassMessageTai(hWnd, Msg, wParam)) {
    return ret;
  }
       if (TryCorrectShellHookMinRectMessageTai(Msg, wParam, lParam)) {
    return ret;
  }
  if (IsTaskbarGeometryMessage(Msg)) {
    ApplySettingsFromTaskbarThreadGeometryChanged();
  } else {
    ApplySettingsFromTaskbarThreadIfRequired();
  }
  return ret;
}
using CTaskBand__ProcessWindowDestroyed_t = void(WINAPI*)(void* pThis, void* pHwnd);
CTaskBand__ProcessWindowDestroyed_t CTaskBand__ProcessWindowDestroyed_Original;
void WINAPI CTaskBand__ProcessWindowDestroyed_Hook(void* pThis, void* pHwnd) {
  Wh_Log(L"CTaskBand::CTaskBand__ProcessWindowDestroyed_Hook Hook");
  if (CTaskBand__ProcessWindowDestroyed_Original) {
    CTaskBand__ProcessWindowDestroyed_Original(pThis, pHwnd);
  }
  ApplySettingsFromTaskbarThreadImmediately();
}
using CTaskBand__InsertItem_t = long(WINAPI*)(void* pThis, void* pHwnd, void** ppTaskItem, void* pHwnd1, void* pHwnd2);
CTaskBand__InsertItem_t CTaskBand__InsertItem_Original;
long WINAPI CTaskBand__InsertItem_Hook(void* pThis, void* pHwnd, void** ppTaskItem, void* pHwnd1, void* pHwnd2) {
  Wh_Log(L"CTaskBand::_InsertItem Hook");
  auto original_call = CTaskBand__InsertItem_Original
      ? CTaskBand__InsertItem_Original(pThis, pHwnd, ppTaskItem, pHwnd1, pHwnd2)
      : E_FAIL;
  ApplySettingsFromTaskbarThreadImmediately();
  return original_call;
}
using CTaskBand__UpdateAllIcons_t = void(WINAPI*)(void* pThis);
CTaskBand__UpdateAllIcons_t CTaskBand__UpdateAllIcons_Original;
void WINAPI CTaskBand__UpdateAllIcons_Hook(void* pThis) {
  Wh_Log(L"CTaskBand::_UpdateAllIcons Hook");
  if (CTaskBand__UpdateAllIcons_Original) {
    CTaskBand__UpdateAllIcons_Original(pThis);
  }
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CTaskBand__TaskOrderChanged_t = void(WINAPI*)(void* pThis, void* pTaskGroup, int param);
CTaskBand__TaskOrderChanged_t CTaskBand__TaskOrderChanged_Original;
void WINAPI CTaskBand__TaskOrderChanged_Hook(void* pThis, void* pTaskGroup, int param) {
  Wh_Log(L"CTaskBand::TaskOrderChanged Hook");
  if (CTaskBand__TaskOrderChanged_Original) {
    CTaskBand__TaskOrderChanged_Original(pThis, pTaskGroup, param);
  }
  ApplySettingsFromTaskbarThreadImmediately();
}
using CImpWndProc__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CImpWndProc__WndProc_t CImpWndProc__WndProc_Original;
__int64 WINAPI CImpWndProc__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  RecordTaskbarInvocationMonitorTai(reinterpret_cast<HWND>(pHwnd), msg);
  __int64 ret = CImpWndProc__WndProc_Original
      ? CImpWndProc__WndProc_Original(pThis, pHwnd, msg, wParam, lParam)
      : 0;
  if (TryCorrectShellHookMinRectMessageTai(msg, static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam))) {
    return ret;
  }
  ApplySettingsFromTaskbarThreadIfRequired();
  return ret;
}
using CTaskBand__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CTaskBand__WndProc_t CTaskBand__WndProc_Original;
__int64 WINAPI CTaskBand__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  RecordTaskbarInvocationMonitorTai(reinterpret_cast<HWND>(pHwnd), msg);
  __int64 ret = CTaskBand__WndProc_Original
      ? CTaskBand__WndProc_Original(pThis, pHwnd, msg, wParam, lParam)
      : 0;
  if (TryCorrectShellHookMinRectMessageTai(msg, static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam))) {
    return ret;
  }
  if (IsTaskbarGeometryMessage(msg)) {
    ApplySettingsFromTaskbarThreadGeometryChanged();
  } else {
    ApplySettingsFromTaskbarThreadIfRequired();
  }
  return ret;
}
using CTaskListWnd__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CTaskListWnd__WndProc_t CTaskListWnd__WndProc_Original;
__int64 WINAPI CTaskListWnd__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  RecordTaskbarInvocationMonitorTai(reinterpret_cast<HWND>(pHwnd), msg);
  __int64 ret = CTaskListWnd__WndProc_Original
      ? CTaskListWnd__WndProc_Original(pThis, pHwnd, msg, wParam, lParam)
      : 0;
  if (TryCorrectShellHookMinRectMessageTai(msg, static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam))) {
    return ret;
  }
  if (IsTaskbarGeometryMessage(msg)) {
    ApplySettingsFromTaskbarThreadGeometryChanged();
  } else {
    ApplySettingsFromTaskbarThreadIfRequired();
  }
  return ret;
}
using CSecondaryTaskBand__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CSecondaryTaskBand__WndProc_t CSecondaryTaskBand__WndProc_Original;
__int64 WINAPI CSecondaryTaskBand__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  RecordTaskbarInvocationMonitorTai(reinterpret_cast<HWND>(pHwnd), msg);
  __int64 ret = CSecondaryTaskBand__WndProc_Original
      ? CSecondaryTaskBand__WndProc_Original(pThis, pHwnd, msg, wParam, lParam)
      : 0;
  if (TryCorrectShellHookMinRectMessageTai(msg, static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam))) {
    return ret;
  }
  if (IsTaskbarGeometryMessage(msg)) {
    ApplySettingsFromTaskbarThreadGeometryChanged();
  } else {
    ApplySettingsFromTaskbarThreadIfRequired();
  }
  return ret;
}
using CTraySearchControl__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CTraySearchControl__WndProc_t CTraySearchControl__WndProc_Original;
__int64 WINAPI CTraySearchControl__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  RecordTaskbarInvocationMonitorTai(reinterpret_cast<HWND>(pHwnd), msg);
  ApplySettingsFromTaskbarThreadIfRequired();
  return CTraySearchControl__WndProc_Original
      ? CTraySearchControl__WndProc_Original(pThis, pHwnd, msg, wParam, lParam)
      : 0;
}
interface ITaskGroup;
interface ITaskItem;
// iconVariants was added in Windows 11 build 26100.9549, and its element type
// renamed in 26100.9818; it is only passed through. On older builds the hook is
// bound to the two-argument function instead; the extra argument then only
// carries whatever is left in its register, and the original ignores it.
using CTaskBand__UpdateItemIcon_WithArgs_t = void(WINAPI*)(void* pThis, ITaskGroup* param1, ITaskItem* param2, void* iconVariants);
CTaskBand__UpdateItemIcon_WithArgs_t CTaskBand__UpdateItemIcon_WithArgs_Original;
void WINAPI CTaskBand__UpdateItemIcon_WithArgs_Hook(void* pThis, ITaskGroup* param1, ITaskItem* param2, void* iconVariants) {
  Wh_Log(L"Method called: CTaskBand__UpdateItemIcon");
  if (CTaskBand__UpdateItemIcon_WithArgs_Original) {
    CTaskBand__UpdateItemIcon_WithArgs_Original(pThis, param1, param2, iconVariants);
  }
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CTaskBand_RemoveIcon_WithArgs_t = void(WINAPI*)(void* pThis, ITaskItem* param1);
CTaskBand_RemoveIcon_WithArgs_t CTaskBand_RemoveIcon_WithArgs_Original;
void WINAPI CTaskBand_RemoveIcon_WithArgs_Hook(void* pThis, ITaskItem* param1) {
  Wh_Log(L"Method called: CTaskBand_RemoveIcon");
  if (CTaskBand_RemoveIcon_WithArgs_Original) {
    CTaskBand_RemoveIcon_WithArgs_Original(pThis, param1);
  }
  ApplySettingsFromTaskbarThreadImmediately();
}
using ITaskbarSettings_get_Alignment_t = HRESULT(WINAPI*)(void* pThis, int* alignment);
ITaskbarSettings_get_Alignment_t ITaskbarSettings_get_Alignment_Original;
HRESULT WINAPI ITaskbarSettings_get_Alignment_Hook(void* pThis, int* alignment) {
  HRESULT ret = ITaskbarSettings_get_Alignment_Original
      ? ITaskbarSettings_get_Alignment_Original(pThis, alignment)
      : E_FAIL;
  Wh_Log(L"Method called: ITaskbarSettings_get_Alignment_Hook alignment: %d", alignment ? *alignment : -1);
  if (alignment && SUCCEEDED(ret)) {
    *alignment = 1;
  }
  return ret;
}
#include <windowsx.h>
using CTaskListWnd_ComputeJumpViewPosition_t = HRESULT(WINAPI*)(void* pThis, void* taskBtnGroup, int param2, winrt::Windows::Foundation::Point* point, HorizontalAlignment* horizontalAlignment, VerticalAlignment* verticalAlignment);
CTaskListWnd_ComputeJumpViewPosition_t CTaskListWnd_ComputeJumpViewPosition_Original;
HRESULT WINAPI CTaskListWnd_ComputeJumpViewPosition_Hook(void* pThis, void* taskBtnGroup, int param2, winrt::Windows::Foundation::Point* point, HorizontalAlignment* horizontalAlignment, VerticalAlignment* verticalAlignment) {
  HRESULT ret = CTaskListWnd_ComputeJumpViewPosition_Original
      ? CTaskListWnd_ComputeJumpViewPosition_Original(pThis, taskBtnGroup, param2, point, horizontalAlignment, verticalAlignment)
      : E_FAIL;
  if (point) {
    DWORD messagePos = GetMessagePos();
    POINT pt{
        GET_X_LPARAM(messagePos),
        GET_Y_LPARAM(messagePos),
    };
    point->X = pt.x;
  }
  return ret;
}
using TrayUI__OnDPIChanged_WithoutArgs_t = void(WINAPI*)(void* pThis);
TrayUI__OnDPIChanged_WithoutArgs_t TrayUI__OnDPIChanged_WithoutArgs_Original;
void WINAPI TrayUI__OnDPIChanged_WithoutArgs_Hook(void* pThis) {
               if (TrayUI__OnDPIChanged_WithoutArgs_Original) {
                   TrayUI__OnDPIChanged_WithoutArgs_Original(pThis);
               }
               RequestTaskbarDimensionInvalidation();
            }
bool HookTaskbarDllSymbolsStartButtonPosition() {
    bool loadedTaskbarDllForHooking = false;
    HMODULE module = GetModuleHandle(L"taskbar.dll");
    if (!module) {
        module = LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        loadedTaskbarDllForHooking = module != nullptr;
    }
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {{{LR"(public: virtual void __cdecl CTaskBand::RemoveIcon(struct ITaskItem *))"}, &CTaskBand_RemoveIcon_WithArgs_Original, CTaskBand_RemoveIcon_WithArgs_Hook},
    {
        {
            LR"(protected: void __cdecl CTaskBand::_UpdateItemIcon(struct ITaskGroup *,struct ITaskItem *,class std::vector<struct TaskbarIcon::IconMetrics,class std::allocator<struct TaskbarIcon::IconMetrics> > const *))",
            // Before Windows 11 build 26100.9818.
            LR"(protected: void __cdecl CTaskBand::_UpdateItemIcon(struct ITaskGroup *,struct ITaskItem *,class std::vector<struct TaskbarIcon::Variant,class std::allocator<struct TaskbarIcon::Variant> > const *))",
            // Before Windows 11 build 26100.9549.
            LR"(protected: void __cdecl CTaskBand::_UpdateItemIcon(struct ITaskGroup *,struct ITaskItem *))",
        },
        &CTaskBand__UpdateItemIcon_WithArgs_Original,
        CTaskBand__UpdateItemIcon_WithArgs_Hook,
        true,  // Only a relayout trigger; a future signature change must not unload the mod.
    },
    {
        {LR"(protected: static __int64 __cdecl CImpWndProc::s_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
        &CImpWndProc__WndProc_Original,
        CImpWndProc__WndProc_Hook,
    },
    {
        {LR"(protected: static __int64 __cdecl CTraySearchControl::s_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
        &CTraySearchControl__WndProc_Original,
        CTraySearchControl__WndProc_Hook,
    },
    {
        {LR"(private: virtual __int64 __cdecl CSecondaryTaskBand::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
        &CSecondaryTaskBand__WndProc_Original,
        CSecondaryTaskBand__WndProc_Hook,
    },
    {
        {LR"(protected: virtual __int64 __cdecl CTaskBand::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
        &CTaskBand__WndProc_Original,
        CTaskBand__WndProc_Hook,
    },
    {
        {LR"(protected: virtual __int64 __cdecl CTaskListWnd::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
        &CTaskListWnd__WndProc_Original,
        CTaskListWnd__WndProc_Hook,
    },
    /////////////////////////////////////
    {
        {LR"(protected: long __cdecl CTaskBand::_InsertItem(struct HWND__ *,struct ITaskItem * *,struct HWND__ *,struct HWND__ *))"},
        &CTaskBand__InsertItem_Original,
        CTaskBand__InsertItem_Hook,
    },
    {
        {LR"(protected: void __cdecl CTaskBand::_UpdateAllIcons(void))"},
        &CTaskBand__UpdateAllIcons_Original,
        CTaskBand__UpdateAllIcons_Hook,
    },
    {
        {LR"(public: virtual void __cdecl CTaskBand::TaskOrderChanged(struct ITaskGroup *,int))"},
        &CTaskBand__TaskOrderChanged_Original,
        CTaskBand__TaskOrderChanged_Hook,
    },
    {
        {LR"(protected: void __cdecl CTaskBand::_ProcessWindowDestroyed(struct HWND__ *))"},
        &CTaskBand__ProcessWindowDestroyed_Original,
        CTaskBand__ProcessWindowDestroyed_Hook,
    },
    {
        {LR"(public: void __cdecl TrayUI::_Hide(void))"},
        &TrayUI__Hide_Original,
        TrayUI__Hide_Hook,
    },
    {
        {LR"(private: void __cdecl CSecondaryTray::_AutoHide(bool))"},
        &CSecondaryTray__AutoHide_Original,
        CSecondaryTray__AutoHide_Hook,
    },
    {
        {LR"(public: virtual __int64 __cdecl TrayUI::WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64,bool *))"},
        &TrayUI_WndProc_Original,
        TrayUI_WndProc_Hook,
    },
    {
        {LR"(private: virtual __int64 __cdecl CSecondaryTray::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
        &CSecondaryTray_v_WndProc_Original,
        CSecondaryTray_v_WndProc_Hook,
    },
    {
        {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings,struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::get_Alignment(int *))"},
        &ITaskbarSettings_get_Alignment_Original,
        ITaskbarSettings_get_Alignment_Hook,
    },
    {
        {LR"(protected: long __cdecl CTaskListWnd::_ComputeJumpViewPosition(struct ITaskBtnGroup *,int,struct Windows::Foundation::Point &,enum Windows::UI::Xaml::HorizontalAlignment &,enum Windows::UI::Xaml::VerticalAlignment &)const )"},
        &CTaskListWnd_ComputeJumpViewPosition_Original,
        CTaskListWnd_ComputeJumpViewPosition_Hook,
    },
    {{LR"(public: void __cdecl TrayUI::_OnDPIChanged(void))"}, &TrayUI__OnDPIChanged_WithoutArgs_Original, TrayUI__OnDPIChanged_WithoutArgs_Hook},
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };
     if (!HookSymbolsTai(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed");
        if (loadedTaskbarDllForHooking) {
            FreeLibrary(module);
        }
        return false;
    }
    return true;
}
using TaskbarTelemetry_StartItemEntranceAnimation_t = void(WINAPI*)(const bool&);
static TaskbarTelemetry_StartItemEntranceAnimation_t orig_StartItemEntranceAnimation = nullptr;
using TaskbarTelemetry_StartItemPlateEntranceAnimation_t = void(WINAPI*)(const bool&);
static TaskbarTelemetry_StartItemPlateEntranceAnimation_t orig_StartItemPlateEntranceAnimation = nullptr;
void WINAPI Hook_StartItemEntranceAnimation_call(const bool& b) {
  Wh_Log(L"[Hook] TaskbarTelemetry::StartItemEntranceAnimation(%d)", b);
  if (orig_StartItemEntranceAnimation) {
    orig_StartItemEntranceAnimation(b);
  }
  ApplySettingsFromTaskbarThreadImmediately();
}
void WINAPI Hook_StartItemPlateEntranceAnimation_call(const bool& b) {
  Wh_Log(L"[Hook] TaskbarTelemetry::StartItemPlateEntranceAnimation(%d)", b);
  if (orig_StartItemPlateEntranceAnimation) {
    orig_StartItemPlateEntranceAnimation(b);
  }
  ApplySettingsFromTaskbarThreadImmediately();
}
using TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_t = void(WINAPI*)(void* pThis);
TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_t TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Original;
static void WINAPI TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Hook(void* pThis) {
  Wh_Log(L"Method called: TaskbarTelemetry_StartEntranceAnimationCompleted");
  if (TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Original) {
    TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Original(pThis);
  }
  return;
}
using TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_t = void(WINAPI*)(void* pThis);
TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_t TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Original;
static void WINAPI TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Hook(void* pThis) {
  if (TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Original) {
    TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Original(pThis);
  }
  Wh_Log(L"Method called: TaskbarTelemetry_StartHideAnimationCompleted");
  return;
}
bool HookTaskbarViewDllSymbolsStartButtonPosition(HMODULE module) {
    // Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {{{LR"(public: static void __cdecl TaskbarTelemetry::StartItemEntranceAnimation<bool const &>(bool const &))"}, &orig_StartItemEntranceAnimation, Hook_StartItemEntranceAnimation_call},
    {{LR"(public: static void __cdecl TaskbarTelemetry::StartItemPlateEntranceAnimation<bool const &>(bool const &))"}, &orig_StartItemPlateEntranceAnimation, Hook_StartItemPlateEntranceAnimation_call},
    {{LR"(public: static void __cdecl TaskbarTelemetry::StartHideAnimationCompleted(void))"}, &TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Original, TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Hook},
    {{LR"(public: static void __cdecl TaskbarTelemetry::StartEntranceAnimationCompleted(void))"}, &TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Original, TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Hook},
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayout,struct winrt::Microsoft::UI::Xaml::Controls::IVirtualizingLayoutOverrides>::ArrangeOverride(void *,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Original,
            TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Hook,
        },
        {
            {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateButtonPadding(void))"},
            &ExperienceToggleButton_UpdateButtonPadding_Original,
            ExperienceToggleButton_UpdateButtonPadding_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Taskbar::ITaskbarFrame>::get_Alignment(int *))"},
            &TaskbarFrame_get_Alignment_Original,
            TaskbarFrame_get_Alignment_Hook,
        },
        {
            {LR"(static  winrt::Taskbar::implementation::ContextMenus::ShowStartButtonContextMenuAsync$_ResumeCoro$1())"},
            &ShowStartButtonContextMenuResumeCoro_Original,
            ShowStartButtonContextMenuResumeCoro_Hook,
        },
    };
    HookStartButtonContextMenuPositionTai(module);
    return HookSymbolsTai(module, symbolHooks, ARRAYSIZE(symbolHooks));
}
void HandleLoadedModuleIfTaskbarView(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_taskbarViewDllLoadedStartButtonPosition && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoadedStartButtonPosition.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);
        RunModuleHooksTai([module] { return HookTaskbarViewDllSymbolsStartButtonPosition(module); });
    }
}
std::wstring GetProcessFileName(DWORD dwProcessId) {
    HANDLE hProcess =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, dwProcessId);
    if (!hProcess) {
        return std::wstring{};
    }
    WCHAR processPath[MAX_PATH];
    DWORD dwSize = ARRAYSIZE(processPath);
    if (!QueryFullProcessImageName(hProcess, 0, processPath, &dwSize)) {
        CloseHandle(hProcess);
        return std::wstring{};
    }
    CloseHandle(hProcess);
    PCWSTR processFileName = wcsrchr(processPath, L'\\');
    if (!processFileName) {
        return std::wstring{};
    }
    processFileName++;
    return processFileName;
}
bool IsStartMenuOpen() {
    bool open = false;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0 ||
                _wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") != 0) {
                return TRUE;
            }
            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId)) {
                return TRUE;
            }
            std::wstring processFileName = GetProcessFileName(dwProcessId);
            if (_wcsicmp(processFileName.c_str(),
                         L"StartMenuExperienceHost.exe") != 0) {
                return TRUE;
            }
            // The start menu window stays cloaked while hidden and is uncloaked
            // while shown.
            BOOL cloaked = FALSE;
            if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                                sizeof(cloaked))) &&
                !cloaked) {
                *(bool*)lParam = true;
            }
            return FALSE;
        },
        (LPARAM)&open);
    return open;
}
HWND GetTaskbarForMonitor(HMONITOR monitor) {
    HWND hTaskbarWnd = FindWindow(L"Shell_TrayWnd", nullptr);
    if (!hTaskbarWnd) {
        return nullptr;
    }
    HMONITOR taskbarMonitor = (HMONITOR)GetProp(hTaskbarWnd, L"TaskbarMonitor");
    if (taskbarMonitor == monitor) {
        return hTaskbarWnd;
    }
    DWORD taskbarThreadId = GetWindowThreadProcessId(hTaskbarWnd, nullptr);
    if (!taskbarThreadId) {
        return nullptr;
    }
    struct EnumData {
        HMONITOR monitor;
        HWND result;
    } enumData = {monitor, nullptr};
    EnumThreadWindows(
        taskbarThreadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& data = *reinterpret_cast<EnumData*>(lParam);
            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }
            if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") != 0) {
                return TRUE;
            }
            HMONITOR taskbarMonitor =
                (HMONITOR)GetProp(hWnd, L"TaskbarMonitor");
            if (taskbarMonitor != data.monitor) {
                return TRUE;
            }
            data.result = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&enumData));
    return enumData.result;
}
// A vertical taskbar window is taller than it's wide, also while auto-hidden.
bool IsVerticalTaskbarOnMonitor(HMONITOR monitor) {
    HWND hTaskbarWnd = GetTaskbarForMonitor(monitor);
    RECT rect;
    if (!hTaskbarWnd || !GetWindowRect(hTaskbarWnd, &rect)) {
        return false;
    }
    return rect.bottom - rect.top > rect.right - rect.left;
}
static bool TextEqualsOrdinalIgnoreCaseFlyoutTai(
    std::wstring_view left,
    std::wstring_view right) {
    if (left.size() != right.size() ||
        left.size() > static_cast<size_t>(std::numeric_limits<int>::max())) {
        return false;
    }
    return CompareStringOrdinal(
               left.data(),
               static_cast<int>(left.size()),
               right.data(),
               static_cast<int>(right.size()),
               TRUE) == CSTR_EQUAL;
}
static std::wstring GetWindowTitleForFlyoutTai(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return L"";
    }
    int length = GetWindowTextLengthW(hwnd);
    if (length <= 0 || length > 32767) {
        return L"";
    }
    std::wstring title(static_cast<size_t>(length) + 1, L'\0');
    int copied = GetWindowTextW(hwnd, title.data(), length + 1);
    if (copied <= 0) {
        return L"";
    }
    title.resize(static_cast<size_t>(copied));
    return title;
}
static bool IsNotificationCenterTitleForFlyoutTai(std::wstring_view title) {
    if (title.empty()) {
        return false;
    }
    // Keep this intentionally conservative. ShellExperienceHost hosts other
    // CoreWindow surfaces such as Share, and those must be left untouched.
    // If a locale is missing, the window is ignored instead of being moved.
    static constexpr PCWSTR kNotificationCenterTitles[] = {
        L"Notification Center",
        L"Notification Centre",
        L"Action Center",
        L"Action Centre",
        L"Centro de notificaciones",
        L"Centre de notifications",
        L"Centro notifiche",
        L"Centro de notificações",
        L"Benachrichtigungscenter",
        L"Benachrichtigungszentrum",
        L"Meldingscentrum",
        L"Centrum powiadomień",
        L"Centrum oznámení",
        L"Centrum upozornění",
        L"Centrum upozornení",
        L"Értesítési központ",
        L"Centru de notificări",
        L"Centar za obavijesti",
        L"Središče za obvestila",
        L"Centar za obaveštenja",
        L"Notifikationscenter",
        L"Meddelelsescenter",
        L"Varslingssenter",
        L"Ilmoituskeskus",
        L"Aviseringscenter",
        L"Teavituskeskus",
        L"Paziņojumu centrs",
        L"Pranešimų centras",
        L"Κέντρο ειδοποιήσεων",
        L"Центр уведомлений",
        L"Центр сповіщень",
        L"Център за известия",
        L"Bildirim merkezi",
        L"Pusat pemberitahuan",
        L"Trung tâm thông báo",
        L"ศูนย์การแจ้งเตือน",
        L"מרכז ההודעות",
        L"מרכז ההתראות",
        L"مركز الإشعارات",
        L"通知中心",
        L"通知センター",
        L"알림 센터",
    };
    for (PCWSTR knownTitle : kNotificationCenterTitles) {
        if (TextEqualsOrdinalIgnoreCaseFlyoutTai(title, knownTitle)) {
            return true;
        }
    }
    return false;
}
static bool IsNotificationCenterShellExperienceHostWindowTai(HWND hwnd) {
    std::wstring title = GetWindowTitleForFlyoutTai(hwnd);
    bool isNotificationCenter = IsNotificationCenterTitleForFlyoutTai(title);
    if (!isNotificationCenter) {
        Wh_Log(
            L"[Flyout] Ignoring ShellExperienceHost CoreWindow hwnd=%08X title='%s'",
            (DWORD)(DWORD_PTR)hwnd,
            title.c_str());
    }
    return isNotificationCenter;
}
using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                          DWORD dwAttribute,
                                          LPCVOID pvAttribute,
                                          DWORD cbAttribute) {
    auto original = [=]() {
        return DwmSetWindowAttribute_Original(hwnd, dwAttribute, pvAttribute,
                                              cbAttribute);
    };
    if (dwAttribute != DWMWA_CLOAK || cbAttribute != sizeof(BOOL)) {
        return original();
    }
    BOOL cloak = *(BOOL*)pvAttribute;
    Wh_Log(L"> %08X %s", (DWORD)(DWORD_PTR)hwnd, cloak ? L"cloak" : L"uncloak");
    if (cloak) {
        return original();
    }
    DWORD processId = 0;
    if (!hwnd || !GetWindowThreadProcessId(hwnd, &processId)) {
        return original();
    }
    TCHAR className[256];
    GetClassName(hwnd, className, 256);
    std::wstring windowClassName(className);
    std::wstring processFileName = GetProcessFileName(processId);
    Wh_Log(L"process: %s, windowClassName: %s",processFileName.c_str(),windowClassName.c_str());
    enum class DwmTarget {
        StartMenu,
        ShellExperienceHost,
        SearchHost,
    };
    DwmTarget target;
    if (_wcsicmp(processFileName.c_str(), L"StartMenuExperienceHost.exe") == 0) {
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
    HMONITOR monitor = ResolveFlyoutMonitorTai(
        hwnd, target == DwmTarget::StartMenu    ? FlyoutKindTai::StartMenu
              : target == DwmTarget::SearchHost ? FlyoutKindTai::Search
                                                : FlyoutKindTai::NotificationCenter);
    UINT monitorDpiX = 96;
    UINT monitorDpiY = 96;
    if (!monitor ||
        FAILED(GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX,
                                &monitorDpiY)) ||
        monitorDpiX == 0 || monitorDpiY == 0) {
        monitorDpiX = 96;
        monitorDpiY = 96;
    }
    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    if (!GetMonitorInfo(monitor, &monitorInfo)) {
    return original();
}
HMONITOR windowMonitor =
    MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
UINT windowDpiX = monitorDpiX;
UINT windowDpiY = monitorDpiY;
if (windowMonitor &&
    (FAILED(GetDpiForMonitor(windowMonitor, MDT_DEFAULT, &windowDpiX,
                             &windowDpiY)) ||
     windowDpiX == 0 || windowDpiY == 0)) {
    windowDpiX = monitorDpiX;
    windowDpiY = monitorDpiY;
}
auto monitorName = GetMonitorName(monitor);
TaskbarFlyoutStateSnapshot taskbarState;
if (!TryGetTaskbarFlyoutStateSnapshot(monitorName, &taskbarState)) {
    return original();
}
    RECT targetRect;
    if (!GetWindowRect(hwnd, &targetRect)) {
        return original();
    }
    int x = targetRect.left;
    int y = targetRect.top;
    int cx = targetRect.right - targetRect.left;
    int cy = targetRect.bottom - targetRect.top;
    float dpiScale = monitorDpiX / 96.0f;
float dpiScaleY = monitorDpiY / 96.0f;
if (windowDpiX != monitorDpiX) {
  cx = MulDiv(cx, monitorDpiX, windowDpiX);
}
if (windowDpiY != monitorDpiY) {
  cy = MulDiv(cy, monitorDpiY, windowDpiY);
}
const bool alignFlyoutInner = GetUserDefinedAlignFlyoutInner();
float absStartX = taskbarState.lastStartButtonXCalculated * dpiScale;
float absRootWidth = taskbarState.lastRootWidth * dpiScale;
float absTargetWidth = taskbarState.lastTargetWidth * dpiScale;
const int monitorLeft = monitorInfo.rcMonitor.left;
int taskbarAlignedY = y;
bool hasTaskbarAlignedY = TryCalculateFlyoutYAboveTaskbar(monitorInfo, cy, dpiScaleY, taskbarAlignedY);
Wh_Log(L"original: monitor=%s left=%d sourceDpi=%ux%u targetDpi=%ux%u taskbarState.lastLeftMostEdgeTray: %f, lastStartButtonXCalculated: %f g_lastRootWidth %f cx: %d, x:%d;cy: %d; y: %d; target:%d g_lastTargetWidth: %f, absStartX: %f; absRootWidth: %f; absTargetWidth: %f", monitorName.c_str(), monitorLeft, windowDpiX, windowDpiY, monitorDpiX, monitorDpiY, taskbarState.lastLeftMostEdgeTray, taskbarState.lastStartButtonXCalculated, taskbarState.lastRootWidth, cx, x, cy, y, target, taskbarState.lastTargetWidth, absStartX, absRootWidth, absTargetWidth);
const int flyoutInnerPaddingPx = GetFlyoutInnerPaddingPx(dpiScale);
if (target == DwmTarget::StartMenu) {
  const int recordedStartMenuWidthDip = Wh_GetIntValue(L"lastRecordedStartMenuWidth", g_lastRecordedStartMenuWidth);
  if (recordedStartMenuWidthDip > 0) {
    g_lastRecordedStartMenuWidth = recordedStartMenuWidthDip;
  }
  const int startMenuWidthPx =
      (g_lastRecordedStartMenuWidth > 0)
          ? static_cast<int>((g_lastRecordedStartMenuWidth * dpiScale) + 0.5f)
          : cx;
  // Fork addition: the redesigned Start menu, whose window spans the monitor
  // with the panel inside it. See StartMenuFrameRecordTai. Such a window with
  // no panel stored for its width and DPI is placed by a guess.
  const int startMenuWindowWidthPx = targetRect.right - targetRect.left;
  const bool startMenuSpansMonitor =
      startMenuWindowWidthPx >=
      monitorInfo.rcMonitor.right - monitorInfo.rcMonitor.left;
  int startMenuFrameLeftPx = 0;
  int startMenuFrameWidthPx = 0;
  bool hasStartMenuFrame = false;
  bool startMenuFrameGuessed = false;
  if (windowDpiX == monitorDpiX) {
    hasStartMenuFrame =
        GetStartMenuFrameTai(startMenuWindowWidthPx, windowDpiX,
                             &startMenuFrameLeftPx, &startMenuFrameWidthPx);
    if (!hasStartMenuFrame && startMenuSpansMonitor &&
        g_settings_startbuttonposition.startMenuOnTheLeft && !g_unloading) {
      startMenuFrameGuessed =
          GuessStartMenuFrameTai(startMenuWindowWidthPx, windowDpiX,
                                 &startMenuFrameLeftPx, &startMenuFrameWidthPx);
      hasStartMenuFrame = startMenuFrameGuessed;
    }
  }
  if (g_settings_startbuttonposition.startMenuOnTheLeft && !g_unloading &&
      hasStartMenuFrame) {
    // The panel goes where the Search branch below puts the Search panel. The
    // window keeps its size, and more than half of it stays on its monitor,
    // so Windows keeps it laid out for that monitor.
    g_startMenuWnd = hwnd;
    int frameLocalX = static_cast<int>(
        absStartX - (alignFlyoutInner ? flyoutInnerPaddingPx
                                      : (startMenuFrameWidthPx / 2.0f)));
    frameLocalX = std::max(
        0, std::min(frameLocalX,
                    static_cast<int>(absRootWidth) - startMenuFrameWidthPx));
    const int halfWindowWidth = cx / 2;
    const int monitorRight = monitorInfo.rcMonitor.right;
    x = std::clamp(monitorLeft + frameLocalX - startMenuFrameLeftPx,
                   monitorLeft - halfWindowWidth + 1,
                   monitorRight - halfWindowWidth - 1);
    if (hasTaskbarAlignedY) {
      y = taskbarAlignedY;
    }
    RememberStartMenuPlacementTai(hwnd, RECT{x, y, x + cx, y + cy}, monitor);
    Wh_Log(L"[StartMenu] panel %d px wide at %d in its window%s, window to "
           L"x=%d",
           startMenuFrameWidthPx, startMenuFrameLeftPx,
           startMenuFrameGuessed ? L" (guessed)" : L"", x);
  } else if (g_settings_startbuttonposition.startMenuOnTheLeft &&
             !g_unloading) {
    // Fork addition: a window as wide as its monitor is the redesigned Start
    // menu with no panel stored for it and none to guess from, which opens
    // where Windows puts it. Logged, so such an open can be told from other
    // causes.
    if (startMenuSpansMonitor) {
      Wh_Log(L"[StartMenu] no panel stored or guessed for a %dx%d window at "
             L"DPI %u (monitor DPI %u) on %s",
             startMenuWindowWidthPx,
             static_cast<int>(targetRect.bottom - targetRect.top), windowDpiX,
             monitorDpiX, monitorName.c_str());
    }
    g_startMenuWnd = hwnd;
    g_startMenuOriginalWidth = cx;
    cx = startMenuWidthPx;
    constexpr int kStartMenuTransparentInsetDip = 12;
    const int startMenuTransparentInsetPx = static_cast<int>(
        (kStartMenuTransparentInsetDip * dpiScale) + 0.5f);
    int localX = static_cast<int>(
        absStartX -
        (alignFlyoutInner ? flyoutInnerPaddingPx
                          : (startMenuWidthPx / 2.0f))) +
        startMenuTransparentInsetPx;
    localX = std::max(
        -startMenuTransparentInsetPx,
        std::min(localX,
                 static_cast<int>(absRootWidth - startMenuWidthPx) +
                     startMenuTransparentInsetPx));
    x = monitorLeft + localX;
    if (hasTaskbarAlignedY) {
      y = taskbarAlignedY;
    }
  } else {
    if (g_startMenuOriginalWidth) {
      cx = g_startMenuOriginalWidth;
    }
    g_startMenuWnd = nullptr;
    g_startMenuOriginalWidth = 0;
    x = monitorLeft;
  }
} else if (target == DwmTarget::SearchHost) {
  // Fork addition: Search's window covers the monitor until Search sizes it
  // to its panel, once, the first time it's shown. Placed then, it could only
  // go to the monitor's corner, and the queued move could land after Search
  // had sized the window and size it back. Search never sizes it again, so
  // the panel opened at the top left until SearchHost restarted. Such a window
  // is left where Windows puts it; the next opens are placed as usual.
  MONITORINFO windowMonitorInfo{.cbSize = sizeof(MONITORINFO)};
  if (cx >= monitorInfo.rcMonitor.right - monitorInfo.rcMonitor.left ||
      (windowMonitor && GetMonitorInfo(windowMonitor, &windowMonitorInfo) &&
       targetRect.right - targetRect.left >=
           windowMonitorInfo.rcMonitor.right - windowMonitorInfo.rcMonitor.left)) {
    Wh_Log(L"[Flyout] Search window covers the monitor (%dx%d), left as is",
           targetRect.right - targetRect.left, targetRect.bottom - targetRect.top);
    return original();
  }
  if (g_settings_startbuttonposition.startMenuOnTheLeft && !g_unloading) {
    g_searchMenuWnd = hwnd;
    g_searchMenuOriginalPos = x;
    g_searchMenuVertical = false;
    int localX = static_cast<int>(absStartX - (alignFlyoutInner ? flyoutInnerPaddingPx : (cx / 2.0f)));
    localX = std::max(0, std::min(localX, static_cast<int>(absRootWidth - cx)));
    x = monitorLeft + localX;
    if (hasTaskbarAlignedY) {
      y = taskbarAlignedY;
    }
  } else {
    x = g_unloading && IsStartMenuOrbLeftAligned()
            ? g_searchMenuOriginalPos
            : monitorLeft + static_cast<int>((absRootWidth - cx) / 2);
    g_searchMenuWnd = nullptr;
    g_searchMenuOriginalPos = 0;
  }
} else if (target == DwmTarget::ShellExperienceHost) {
  int lastRecordedTrayRightMostEdgeForMonitor = taskbarState.lastRightMostEdgeTray;
  if (y != 0) {
    return original();
  }
  // Fork addition: moved on the main display only (the primaryOnly option of
  // the NotificationCenter setting). Bail out entirely on
  // non-primary monitors so Windows keeps its native placement there. This has
  // to be an early return -- folding it into the condition below would fall
  // into the else branch, which right-aligns to the taskbar root width.
  if (GetUserDefinedNotificationCenterPrimaryOnly() &&
      monitor != MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY)) {
    return original();
  }
  if (g_settings_startbuttonposition.MoveFlyoutNotificationCenter && !g_unloading) {
    int localX = static_cast<int>(lastRecordedTrayRightMostEdgeForMonitor * dpiScale - (alignFlyoutInner ? (cx - flyoutInnerPaddingPx) : (cx / 2.0f)));
    localX = std::max(0, std::min(localX, static_cast<int>(absRootWidth - cx)));
    x = monitorLeft + localX;
  } else {
    x = monitorLeft + static_cast<int>(absRootWidth - cx);
  }
}
Wh_Log(L"Recalc: monitor=%s taskbarState.lastLeftMostEdgeTray: %f, lastStartButtonXCalculated: %f g_lastRootWidth %f cx: %d, x:%d;cy: %d; y: %d; target:%d g_lastTargetWidth: %f, absStartX: %f; absRootWidth: %f; absTargetWidth: %f", monitorName.c_str(), taskbarState.lastLeftMostEdgeTray, taskbarState.lastStartButtonXCalculated, taskbarState.lastRootWidth, cx, x, cy, y, target, taskbarState.lastTargetWidth, absStartX, absRootWidth, absTargetWidth);
// Fork addition: mirror the final placement to the windhawk_popup_log.txt
// file under %TEMP% (see LogFlyoutPlacementToFileTai). No backslash in this
// comment on purpose: this file is injected via replace_regex, and re.sub
// treats backslash escapes in the replacement string.
LogFlyoutPlacementToFileTai(L"Recalc", monitorName.c_str(), static_cast<int>(target),
                            monitorDpiX, monitorDpiY, windowDpiX, windowDpiY,
                            targetRect, x, y, cx, cy,
                            taskbarState.lastStartButtonXCalculated,
                            taskbarState.lastRootWidth,
                            taskbarState.lastTargetWidth);
MoveFlyoutWindowTai(hwnd, x, y, cx, cy);
    return original();
}
using SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar_t =
    RECT*(WINAPI*)(void* pThis,
                   RECT* result,
                   const void* monitorInfo,
                   bool rtl,
                   int width,
                   int height,
                   bool fullWidth);
SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar_t
    SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar;
using Mirror_IsThreadRTL_t = int(WINAPI*)();
Mirror_IsThreadRTL_t Mirror_IsThreadRTL;
// Depending on how the search app is activated, the search window positioner
// places the window by the search button and then, for a center-aligned
// taskbar, centers it on the monitor, instead of using its usual position, such
// as by the search box. With the search button pinned to the left, the usual
// position is used, which is also where the search app expects the search box
// to be. A vertical taskbar has no search box, and the window stays centered.
// When opened from the Start menu, the window is left as is, to be positioned
// along with the Start menu.
using SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_t =
    void(WINAPI*)(void* pThis,
                  RECT* appRect,
                  const void* monitorInfo,
                  int width);
SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_t
    SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Original;
void WINAPI
SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Hook(
    void* pThis,
    RECT* appRect,
    const void* monitorInfo,
    int width) {
    RECT originalRect = *appRect;
    SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Original(
        pThis, appRect, monitorInfo, width);
    if (!g_settings_startbuttonposition.otherSystemButtonsOnTheLeft || g_unloading) {
        return;
    }
    // Not centered horizontally, e.g. with a vertical taskbar.
    if (appRect->left == originalRect.left || IsStartMenuOpen()) {
        return;
    }
    RECT rect;
    SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar(
        pThis, &rect, monitorInfo, Mirror_IsThreadRTL() != 0, width, 0, false);
    // The usual positioning centers the window if it doesn't fit by the search
    // box. The monitor info starts with the monitor rect.
    const RECT* monitorRect = (const RECT*)monitorInfo;
    if (rect.left < monitorRect->left || rect.right > monitorRect->right) {
        return;
    }
    appRect->left = rect.left;
}
bool HookTwinuiPcshellSymbols() {
    HMODULE module = LoadLibraryEx(L"twinui.pcshell.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load twinui.pcshell.dll");
        return false;
    }
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
        {
            {LR"(private: struct tagRECT __cdecl SearchBoxOnTaskbarSearchAppPositioner::GetAppRectForSearchBoxOnTaskbar(struct MonitorInfo const &,bool,int,int,bool))"},
            &SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar,
        },
        {
            {LR"(int __cdecl Mirror_IsThreadRTL(void))"},
            &Mirror_IsThreadRTL,
        },
        {
            {LR"(private: void __cdecl SearchBoxOnTaskbarSearchAppPositioner::AdjustAppRectForCenterAlignedTaskbar(struct tagRECT *,struct MonitorInfo,int))"},
            &SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Original,
            SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Hook,
        },
    };
    return HookSymbolsTai(module, twinuiPcshellHooks,
                       ARRAYSIZE(twinuiPcshellHooks));
}
namespace StartMenuUI {
// Overrides a property's local value, keeping the latest local value set by
// Windows to restore it, or to clear the property if there's none.
template <typename T>
class PropertyOverride {
   public:
    using PropertyGetter = DependencyProperty (*)();
    explicit PropertyOverride(PropertyGetter property) : m_property(property) {}
    void Set(DependencyObject element, T value) {
        auto property = m_property();
        auto localValue = element.ReadLocalValue(property).try_as<T>();
        if (m_element.get() != element || localValue != m_value) {
            m_element = element;
            m_windowsValue = localValue;
        }
        m_value = value;
        element.SetValue(property, winrt::box_value(value));
    }
    void Restore() {
        auto element = m_element.get();
        m_element = nullptr;
        if (!element) {
            return;
        }
        auto property = m_property();
        if (element.ReadLocalValue(property).try_as<T>() != m_value) {
            return;
        }
        if (m_windowsValue) {
            element.SetValue(property, winrt::box_value(*m_windowsValue));
        } else {
            element.ClearValue(property);
        }
    }
    // Stops overriding, leaving the current value.
    void Release() { m_element = nullptr; }
   private:
    PropertyGetter m_property;
    winrt::weak_ref<DependencyObject> m_element;
    std::optional<T> m_windowsValue;
    T m_value{};
};
// The Start menu is moved to the left, or to the top with a vertical taskbar,
// which has the Start menu next to it. Its position along the other axis is
// left to Windows, which sets it for the side the taskbar is docked to, also
// when the taskbar orientation changes.
bool g_inApplyStyle;
PropertyOverride<double> g_canvasTopOverride{&Controls::Canvas::TopProperty};
PropertyOverride<double> g_canvasLeftOverride{&Controls::Canvas::LeftProperty};
PropertyOverride<VerticalAlignment> g_verticalAlignmentOverride{
    &FrameworkElement::VerticalAlignmentProperty};
PropertyOverride<HorizontalAlignment> g_horizontalAlignmentOverride{
    &FrameworkElement::HorizontalAlignmentProperty};
PropertyOverride<Thickness> g_marginOverride{&FrameworkElement::MarginProperty};
winrt::weak_ref<DependencyObject> g_startSizingFrameWeakRef;
int64_t g_canvasTopPropertyChangedToken;
int64_t g_canvasLeftPropertyChangedToken;
winrt::weak_ref<DependencyObject> g_frameRootWeakRef;
int64_t g_verticalAlignmentPropertyChangedToken;
int64_t g_horizontalAlignmentPropertyChangedToken;
winrt::event_token g_visibilityChangedToken;
HWND GetCoreWnd() {
    struct ENUM_WINDOWS_PARAM {
        HWND* hWnd;
    };
    HWND hWnd = nullptr;
    ENUM_WINDOWS_PARAM param = {&hWnd};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;
            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }
            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }
            if (_wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") == 0) {
                *param.hWnd = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&param);
    return hWnd;
}
void ApplyStyle();
void ApplyStyleClassicStartMenu(FrameworkElement content, HMONITOR monitor) {
    // Must be explicitly global-qualified: this file is injected into
    // namespace StartMenuUI, which declares its own `void ApplyStyle();`.
    // Unqualified lookup stops at that inner declaration and never reaches
    // the global two-argument overload defined in win-dock-mod.cpp.
    ::ApplyStyle(content, GetMonitorName(monitor));
}
void ApplyStyleRedesignedStartMenu(FrameworkElement content,
                                   bool verticalTaskbar) {
    FrameworkElement frameRoot = FindChildByName(content, L"FrameRoot");
    if (!frameRoot) {
        Wh_Log(L"Failed to find Start menu frame root");
        return;
    }
    if (g_unloading) {
        g_horizontalAlignmentOverride.Restore();
        g_verticalAlignmentOverride.Restore();
        g_marginOverride.Restore();
        return;
    }
    g_marginOverride.Restore();
    if (verticalTaskbar) {
        g_horizontalAlignmentOverride.Release();
        // Keep the vertical margin set by Windows, moved to the bottom so that
        // it doesn't offset the menu from the top.
        auto margin = frameRoot.Margin();
        margin.Bottom += margin.Top;
        margin.Top = 0;
        g_marginOverride.Set(frameRoot, margin);
        g_verticalAlignmentOverride.Set(frameRoot, VerticalAlignment::Top);
    } else {
        g_verticalAlignmentOverride.Release();
        g_horizontalAlignmentOverride.Set(frameRoot, HorizontalAlignment::Center);
    }
    if (!g_frameRootWeakRef.get()) {
        auto frameRootDo = frameRoot.as<DependencyObject>();
        g_frameRootWeakRef = frameRootDo;
        g_verticalAlignmentPropertyChangedToken =
            frameRootDo.RegisterPropertyChangedCallback(
                FrameworkElement::VerticalAlignmentProperty(),
                [](DependencyObject sender, DependencyProperty property) {
                    auto alignment =
                        sender.as<FrameworkElement>().VerticalAlignment();
                    Wh_Log(L"FrameRoot VerticalAlignment changed to %d",
                           static_cast<int>(alignment));
                    if (!g_inApplyStyle) {
                        ApplyStyle();
                    }
                });
        g_horizontalAlignmentPropertyChangedToken =
            frameRootDo.RegisterPropertyChangedCallback(
                FrameworkElement::HorizontalAlignmentProperty(),
                [](DependencyObject sender, DependencyProperty property) {
                    auto alignment =
                        sender.as<FrameworkElement>().HorizontalAlignment();
                    Wh_Log(L"FrameRoot HorizontalAlignment changed to %d",
                           static_cast<int>(alignment));
                    if (!g_inApplyStyle) {
                        ApplyStyle();
                    }
                });
    }
}
void ApplyStyle() {
    g_inApplyStyle = true;
    HWND coreWnd = GetCoreWnd();
    HMONITOR monitor = MonitorFromWindow(coreWnd, MONITOR_DEFAULTTONEAREST);
    bool verticalTaskbar = IsVerticalTaskbarOnMonitor(monitor);
    Wh_Log(L"Applying Start menu style for monitor %p, vertical taskbar: %d",
           monitor, verticalTaskbar);
    auto window = Window::Current();
    FrameworkElement content = window.Content().as<FrameworkElement>();
    winrt::hstring contentClassName = winrt::get_class_name(content);
    Wh_Log(L"Start menu content class name: %s", contentClassName.c_str());
    if (contentClassName == L"Windows.UI.Xaml.Controls.Canvas") {
        ApplyStyleClassicStartMenu(content, monitor);
    } else if (contentClassName == L"StartMenu.StartBlendedFlexFrame") {
        ApplyStyleClassicStartMenu(content, monitor);
    } else {
        Wh_Log(L"Error: Unsupported Start menu content class name");
    }
    g_inApplyStyle = false;
}
void Init() {
    if (g_visibilityChangedToken) {
        return;
    }
    auto window = Window::Current();
    if (!window) {
        return;
    }
    g_visibilityChangedToken = window.VisibilityChanged(
        [](winrt::Windows::Foundation::IInspectable const& sender,
           winrt::Windows::UI::Core::VisibilityChangedEventArgs const& args) {
            Wh_Log(L"Window visibility changed: %d", args.Visible());
            if (args.Visible()) {
                ApplyStyle();
            }
        });
    ApplyStyle();
}
void Uninit() {
    if (!g_visibilityChangedToken) {
        return;
    }
    auto window = Window::Current();
    if (!window) {
        return;
    }
    window.VisibilityChanged(g_visibilityChangedToken);
    g_visibilityChangedToken = {};
    auto startSizingFrameDo = g_startSizingFrameWeakRef.get();
    if (startSizingFrameDo) {
        if (g_canvasTopPropertyChangedToken) {
            startSizingFrameDo.UnregisterPropertyChangedCallback(
                Controls::Canvas::TopProperty(),
                g_canvasTopPropertyChangedToken);
            g_canvasTopPropertyChangedToken = 0;
        }
        if (g_canvasLeftPropertyChangedToken) {
            startSizingFrameDo.UnregisterPropertyChangedCallback(
                Controls::Canvas::LeftProperty(),
                g_canvasLeftPropertyChangedToken);
            g_canvasLeftPropertyChangedToken = 0;
        }
    }
    g_startSizingFrameWeakRef = nullptr;
    auto frameRootDo = g_frameRootWeakRef.get();
    if (frameRootDo) {
        if (g_verticalAlignmentPropertyChangedToken) {
            frameRootDo.UnregisterPropertyChangedCallback(
                FrameworkElement::VerticalAlignmentProperty(),
                g_verticalAlignmentPropertyChangedToken);
            g_verticalAlignmentPropertyChangedToken = 0;
        }
        if (g_horizontalAlignmentPropertyChangedToken) {
            frameRootDo.UnregisterPropertyChangedCallback(
                FrameworkElement::HorizontalAlignmentProperty(),
                g_horizontalAlignmentPropertyChangedToken);
            g_horizontalAlignmentPropertyChangedToken = 0;
        }
    }
    g_frameRootWeakRef = nullptr;
    ApplyStyle();
}
void SettingsChanged() {
    ApplyStyle();
}
using RoGetActivationFactory_t = decltype(&RoGetActivationFactory);
RoGetActivationFactory_t RoGetActivationFactory_Original;
HRESULT WINAPI RoGetActivationFactory_Hook(HSTRING activatableClassId,
                                           REFIID iid,
                                           void** factory) {
    thread_local static bool isInHook;
    if (isInHook) {
        return RoGetActivationFactory_Original(activatableClassId, iid,
                                               factory);
    }
    isInHook = true;
    if (wcscmp(WindowsGetStringRawBuffer(activatableClassId, nullptr),
               L"Windows.UI.Xaml.Hosting.XamlIsland") == 0) {
        try {
            Init();
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
    HRESULT ret =
        RoGetActivationFactory_Original(activatableClassId, iid, factory);
    isInHook = false;
    return ret;
}
}  // namespace StartMenuUI
void RestoreMenuPositions() {
    if (g_searchMenuWnd) {
        HMONITOR monitor =
            MonitorFromWindow(g_searchMenuWnd, MONITOR_DEFAULTTONEAREST);
        RECT rect;
        // The saved position is an absolute coordinate, valid only on the
        // monitor where it was recorded.
        if (monitor == g_searchMenuMonitor &&
            GetWindowRect(g_searchMenuWnd, &rect)) {
            int x = rect.left;
            int y = rect.top;
            int cx = rect.right - rect.left;
            int cy = rect.bottom - rect.top;
            int& pos = g_searchMenuVertical ? y : x;
            if (g_searchMenuOriginalPos != pos) {
                pos = g_searchMenuOriginalPos;
                SetWindowPos(g_searchMenuWnd, nullptr, x, y, cx, cy,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
        g_searchMenuWnd = nullptr;
        g_searchMenuMonitor = nullptr;
    }
}
void LoadSettingsStartButtonPosition() {
    g_settings_startbuttonposition.otherSystemButtonsOnTheLeft =
        Wh_GetIntSetting(L"otherSystemButtonsOnTheLeft");
    g_settings_startbuttonposition.startMenuOnTheLeft = Wh_GetIntSetting(L"Flyouts.MoveFlyoutStartMenu");
g_settings_startbuttonposition.MoveFlyoutNotificationCenter = !IsSettingOptionTai(L"Flyouts.NotificationCenter", L"windows");
    g_settings_startbuttonposition.searchMenuPositionInAllCases =
        Wh_GetIntSetting(L"searchMenuPositionInAllCases");
}
BOOL Wh_ModInitStartButtonPosition() {
    LoadSettingsStartButtonPosition();
    g_target = Target::Explorer;
    WCHAR moduleFilePath[MAX_PATH];
    switch (
        GetModuleFileName(nullptr, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
        case 0:
        case ARRAYSIZE(moduleFilePath):
            Wh_Log(L"GetModuleFileName failed");
            return FALSE;
        default:
            if (PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\')) {
                moduleFileName++;
                if (_wcsicmp(moduleFileName, L"StartMenuExperienceHost.exe") ==
                    0) {
                    g_target = Target::StartMenuExperienceHost;
                }
            } else {
                Wh_Log(L"GetModuleFileName returned an unsupported path");
                return FALSE;
            }
            break;
    }
    if (g_target == Target::StartMenuExperienceHost) {
        if (!g_settings_startbuttonposition.startMenuOnTheLeft) {
            return FALSE;
        }
        HMODULE winrtModule =
            GetModuleHandle(L"api-ms-win-core-winrt-l1-1-0.dll");
        auto pRoGetActivationFactory =
            (decltype(&RoGetActivationFactory))GetProcAddress(
                winrtModule, "RoGetActivationFactory");
        WindhawkUtils::SetFunctionHook(
            pRoGetActivationFactory, StartMenuUI::RoGetActivationFactory_Hook,
            &StartMenuUI::RoGetActivationFactory_Original);
        return TRUE;
    }
    if (!HookTaskbarDllSymbolsStartButtonPosition()) {
        return FALSE;
    }
    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoadedStartButtonPosition = true;
        if (!HookTaskbarViewDllSymbolsStartButtonPosition(taskbarViewModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Taskbar view module not loaded yet");
        // Fork addition: the taskbar icon size module's LoadLibraryExW_Hook
        // passes the module on (see HandleLoadedModuleIfTaskbarView).
    }
    HMODULE dwmapiModule =
        LoadLibraryEx(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (dwmapiModule) {
        auto pDwmSetWindowAttribute =
            (decltype(&DwmSetWindowAttribute))GetProcAddress(
                dwmapiModule, "DwmSetWindowAttribute");
        if (pDwmSetWindowAttribute) {
            WindhawkUtils::SetFunctionHook(pDwmSetWindowAttribute,
                                           DwmSetWindowAttribute_Hook,
                                           &DwmSetWindowAttribute_Original);
        }
    }
    return TRUE;
}
void Wh_ModAfterInitStartButtonPosition() {
    if (g_target == Target::Explorer) {
        if (!g_taskbarViewDllLoadedStartButtonPosition) {
            if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
                if (!g_taskbarViewDllLoadedStartButtonPosition.exchange(true)) {
                    Wh_Log(L"Got Taskbar.View.dll");
                    if (HookTaskbarViewDllSymbolsStartButtonPosition(taskbarViewModule)) {
                        Wh_ApplyHookOperations();
                    }
                }
            }
        }
        HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
        if (hTaskbarWnd) {
            ApplySettingsStartButtonPosition(hTaskbarWnd);
        }
    } else if (g_target == Target::StartMenuExperienceHost) {
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Initializing - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::Init(); }, nullptr);
        }
    }
}
void Wh_ModBeforeUninitStartButtonPosition() {
    g_unloading = true;
    if (g_target == Target::Explorer) {
        HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
        if (hTaskbarWnd) {
            ApplySettingsStartButtonPosition(hTaskbarWnd);
        }
    } else if (g_target == Target::StartMenuExperienceHost) {
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Uninitializing - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::Uninit(); }, nullptr);
        }
    }
}
void Wh_ModUninitStartButtonPosition() {if(true)return;
    if (g_target == Target::Explorer) {
        RestoreMenuPositions();
    }
}
BOOL Wh_ModSettingsChangedStartButtonPosition() {
    if (g_target == Target::Explorer) {
        RestoreMenuPositions();
    }
    LoadSettingsStartButtonPosition();
    if (g_target == Target::Explorer) {
        HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
        if (hTaskbarWnd) {
            ApplySettingsStartButtonPosition(hTaskbarWnd);
        }
    } else if (g_target == Target::StartMenuExperienceHost) {
        if (!g_settings_startbuttonposition.startMenuOnTheLeft) {
            return FALSE;
        }
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Applying settings - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::SettingsChanged(); },
                nullptr);
        }
    }
    return TRUE;
}
// ---- WindhawkBlur support ---------------------------------------------------
// Based on the WindhawkBlur/XamlBlurBrush approach used by Windows 11 Taskbar Styler.
// Yoinked from ramensoftware windows-11-taskbar-styler
// which is yoinked from https://github.com/TranslucentTB/TranslucentTB/blob/release/ExplorerTAP/XamlBlurBrush.cpp
#include <dwmapi.h>
#include <chrono>
#include <string>
#include <regex>
#include <sstream>
#include <algorithm>
#include <unordered_map>
#include <limits>
#include <utility>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <functional>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>
#include <commctrl.h>
#include <roapi.h>
#include <winstring.h>
#include <string_view>
#include <vector>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Search.h>
#include <chrono>
#include <thread>
#include <windows.h>
#include <psapi.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <mutex>
#include <cmath>
#include <cwctype>
using namespace winrt::Windows::UI::Xaml;
#include <cmath>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.System.Power.h>
#include <winrt/Windows.UI.ViewManagement.h>
namespace wf = winrt::Windows::Foundation;
namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
#ifndef BUILD_WINDOWS
namespace ABI {
#endif
namespace Windows {
namespace Graphics {
namespace Effects {
typedef interface IGraphicsEffectSource IGraphicsEffectSource;
typedef interface IGraphicsEffectD2D1Interop IGraphicsEffectD2D1Interop;
typedef enum GRAPHICS_EFFECT_PROPERTY_MAPPING {
  GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3,
  GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4
} GRAPHICS_EFFECT_PROPERTY_MAPPING;
#undef INTERFACE
#define INTERFACE IGraphicsEffectD2D1Interop
DECLARE_INTERFACE_IID_(IGraphicsEffectD2D1Interop, IUnknown, "2FC57384-A068-44D7-A331-30982FCF7177") {
  STDMETHOD(GetEffectId)(_Out_ GUID* id) PURE;
  STDMETHOD(GetNamedPropertyMapping)(LPCWSTR name, _Out_ UINT* index, _Out_ GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) PURE;
  STDMETHOD(GetPropertyCount)(_Out_ UINT* count) PURE;
  STDMETHOD(GetProperty)(UINT index, _Outptr_ winrt::impl::abi_t<wf::IPropertyValue>** value) PURE;
  STDMETHOD(GetSource)(UINT index, _Outptr_ IGraphicsEffectSource** source) PURE;
  STDMETHOD(GetSourceCount)(_Out_ UINT* count) PURE;
};
}  // namespace Effects
}  // namespace Graphics
}  // namespace Windows
#ifndef BUILD_WINDOWS
}  // namespace ABI
#endif
template <>
inline constexpr winrt::guid winrt::impl::guid_v<ABI::Windows::Graphics::Effects::IGraphicsEffectSource>{
    winrt::impl::guid_v<wge::IGraphicsEffectSource>};
template <>
inline constexpr winrt::guid winrt::impl::guid_v<ABI::Windows::Graphics::Effects::IGraphicsEffectD2D1Interop>{
    0x2FC57384, 0xA068, 0x44D7, {0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77}};
namespace awge = ABI::Windows::Graphics::Effects;
inline void CopyWindhawkBlurPropertyValueToAbi(wf::IPropertyValue const& propertyValue, winrt::impl::abi_t<wf::IPropertyValue>** value) {
  winrt::copy_to_abi(propertyValue, *reinterpret_cast<void**>(value));
}
typedef enum MY_D2D1_GAUSSIANBLUR_OPTIMIZATION {
  MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_SPEED = 0,
  MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED = 1,
  MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_QUALITY = 2,
  MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_FORCE_DWORD = 0xffffffff
} MY_D2D1_GAUSSIANBLUR_OPTIMIZATION;
struct CompositeEffect : winrt::implements<CompositeEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop> {
  std::vector<wge::IGraphicsEffectSource> Sources;
  D2D1_COMPOSITE_MODE Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
  winrt::hstring m_name = L"CompositeEffect";
  HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override { if (!id) return E_INVALIDARG; *id = CLSID_D2D1Composite; return S_OK; }
  HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
    if (!index || !mapping) return E_INVALIDARG;
    if (std::wstring_view(name) == L"Mode") { *index = D2D1_COMPOSITE_PROP_MODE; *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT; return S_OK; }
    return E_INVALIDARG;
  }
  HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override { if (!count) return E_INVALIDARG; *count = 1; return S_OK; }
  HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
    if (!value) return E_INVALIDARG;
    if (index != D2D1_COMPOSITE_PROP_MODE) return E_BOUNDS;
    CopyWindhawkBlurPropertyValueToAbi(wf::PropertyValue::CreateUInt32(static_cast<UINT32>(Mode)).as<wf::IPropertyValue>(), value);
    return S_OK;
  } catch (...) { return winrt::to_hresult(); }
  HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override try {
    if (!source) return E_INVALIDARG;
    winrt::copy_to_abi(Sources.at(index), *reinterpret_cast<void**>(source));
    return S_OK;
  } catch (...) { return winrt::to_hresult(); }
  HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override { if (!count) return E_INVALIDARG; *count = static_cast<UINT>(Sources.size()); return S_OK; }
  winrt::hstring Name() { return m_name; }
  void Name(winrt::hstring value) { m_name = std::move(value); }
};
struct FloodEffect : winrt::implements<FloodEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop> {
  winrt::Windows::UI::Color Color{};
  winrt::hstring m_name = L"FloodEffect";
  HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override { if (!id) return E_INVALIDARG; *id = CLSID_D2D1Flood; return S_OK; }
  HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
    if (!index || !mapping) return E_INVALIDARG;
    if (std::wstring_view(name) == L"Color") { *index = D2D1_FLOOD_PROP_COLOR; *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT; return S_OK; }
    return E_INVALIDARG;
  }
  HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override { if (!count) return E_INVALIDARG; *count = 1; return S_OK; }
  HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
    if (!value) return E_INVALIDARG;
    if (index != D2D1_FLOOD_PROP_COLOR) return E_BOUNDS;
    float rgba[] = {Color.R / 255.0f, Color.G / 255.0f, Color.B / 255.0f, Color.A / 255.0f};
    CopyWindhawkBlurPropertyValueToAbi(wf::PropertyValue::CreateSingleArray(winrt::array_view<float const>(rgba, rgba + 4)).as<wf::IPropertyValue>(), value);
    return S_OK;
  } catch (...) { return winrt::to_hresult(); }
  HRESULT STDMETHODCALLTYPE GetSource(UINT, awge::IGraphicsEffectSource** source) noexcept override { if (!source) return E_INVALIDARG; return E_BOUNDS; }
  HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override { if (!count) return E_INVALIDARG; *count = 0; return S_OK; }
  winrt::hstring Name() { return m_name; }
  void Name(winrt::hstring value) { m_name = std::move(value); }
};
struct GaussianBlurEffect : winrt::implements<GaussianBlurEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop> {
  wge::IGraphicsEffectSource Source{nullptr};
  float BlurAmount = 30.0f;
  MY_D2D1_GAUSSIANBLUR_OPTIMIZATION Optimization = MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED;
  D2D1_BORDER_MODE BorderMode = D2D1_BORDER_MODE_SOFT;
  winrt::hstring m_name = L"GaussianBlurEffect";
  HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override { if (!id) return E_INVALIDARG; *id = CLSID_D2D1GaussianBlur; return S_OK; }
  HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
    if (!index || !mapping) return E_INVALIDARG;
    const std::wstring_view n(name);
    if (n == L"BlurAmount") { *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION; *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT; return S_OK; }
    if (n == L"Optimization") { *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION; *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT; return S_OK; }
    if (n == L"BorderMode") { *index = D2D1_GAUSSIANBLUR_PROP_BORDER_MODE; *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT; return S_OK; }
    return E_INVALIDARG;
  }
  HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override { if (!count) return E_INVALIDARG; *count = 3; return S_OK; }
  HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
    if (!value) return E_INVALIDARG;
    switch (index) {
      case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION: CopyWindhawkBlurPropertyValueToAbi(wf::PropertyValue::CreateSingle(BlurAmount).as<wf::IPropertyValue>(), value); break;
      case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION: CopyWindhawkBlurPropertyValueToAbi(wf::PropertyValue::CreateUInt32(static_cast<UINT32>(Optimization)).as<wf::IPropertyValue>(), value); break;
      case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE: CopyWindhawkBlurPropertyValueToAbi(wf::PropertyValue::CreateUInt32(static_cast<UINT32>(BorderMode)).as<wf::IPropertyValue>(), value); break;
      default: return E_BOUNDS;
    }
    return S_OK;
  } catch (...) { return winrt::to_hresult(); }
  HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override {
    if (!source) return E_INVALIDARG;
    if (index == 0 && Source) { winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source)); return S_OK; }
    return E_BOUNDS;
  }
  HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override { if (!count) return E_INVALIDARG; *count = 1; return S_OK; }
  winrt::hstring Name() { return m_name; }
  void Name(winrt::hstring value) { m_name = std::move(value); }
};
struct ColorMatrixEffect : winrt::implements<ColorMatrixEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop> {
  wge::IGraphicsEffectSource Source{nullptr};
  float Matrix[20] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0};
  uint32_t AlphaMode = D2D1_COLORMATRIX_ALPHA_MODE_PREMULTIPLIED;
  bool ClampOutput = false;
  winrt::hstring m_name = L"ColorMatrixEffect";
  HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override { if (!id) return E_INVALIDARG; *id = CLSID_D2D1ColorMatrix; return S_OK; }
  HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
    if (!index || !mapping) return E_INVALIDARG;
    const std::wstring_view n(name);
    if (n == L"ColorMatrix") { *index = D2D1_COLORMATRIX_PROP_COLOR_MATRIX; *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT; return S_OK; }
    if (n == L"AlphaMode") { *index = D2D1_COLORMATRIX_PROP_ALPHA_MODE; *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT; return S_OK; }
    if (n == L"ClampOutput") { *index = D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT; *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT; return S_OK; }
    return E_INVALIDARG;
  }
  HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override { if (!count) return E_INVALIDARG; *count = 3; return S_OK; }
  HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
    if (!value) return E_INVALIDARG;
    switch (index) {
      case D2D1_COLORMATRIX_PROP_COLOR_MATRIX: CopyWindhawkBlurPropertyValueToAbi(wf::PropertyValue::CreateSingleArray(winrt::array_view<float const>(Matrix, Matrix + 20)).as<wf::IPropertyValue>(), value); break;
      case D2D1_COLORMATRIX_PROP_ALPHA_MODE: CopyWindhawkBlurPropertyValueToAbi(wf::PropertyValue::CreateUInt32(AlphaMode).as<wf::IPropertyValue>(), value); break;
      case D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT: CopyWindhawkBlurPropertyValueToAbi(wf::PropertyValue::CreateBoolean(ClampOutput).as<wf::IPropertyValue>(), value); break;
      default: return E_BOUNDS;
    }
    return S_OK;
  } catch (...) { return winrt::to_hresult(); }
  HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override {
    if (!source) return E_INVALIDARG;
    if (index == 0 && Source) { winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source)); return S_OK; }
    return E_BOUNDS;
  }
  HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override { if (!count) return E_INVALIDARG; *count = 1; return S_OK; }
  winrt::hstring Name() { return m_name; }
  void Name(winrt::hstring value) { m_name = std::move(value); }
};
class XamlBlurBrush;
// Fork addition: see RebuildWindhawkBlurBackdropsTai.
void RegisterWindhawkBlurBrushTai(winrt::weak_ref<XamlBlurBrush> brush);
class XamlBlurBrush : public Media::XamlCompositionBrushBaseT<XamlBlurBrush> {
 public:
  XamlBlurBrush(UIElement element,
                float blurAmount,
                winrt::Windows::UI::Color tint,
                std::optional<uint8_t> tintOpacity,
                winrt::hstring tintThemeResourceKey,
                std::optional<float> tintLuminosityOpacity,
                std::optional<float> tintSaturation,
                std::optional<float> inversionAmount,
                std::optional<winrt::Windows::UI::Color> fallbackColor,
                winrt::hstring fallbackThemeResourceKey)
      : m_compositor(wuxh::ElementCompositionPreview::GetElementVisual(element).Compositor()),
        m_blurAmount(blurAmount),
        m_tint(tint),
        m_tintOpacity(tintOpacity),
        m_tintThemeResourceKey(std::move(tintThemeResourceKey)),
        m_tintLuminosityOpacity(tintLuminosityOpacity),
        m_tintSaturation(tintSaturation),
        m_inversionAmount(inversionAmount),
        m_fallbackColor(fallbackColor),
        m_fallbackThemeResourceKey(std::move(fallbackThemeResourceKey)) {
    RegisterWindhawkBlurBrushTai(get_weak());
    auto fe = element.try_as<FrameworkElement>();
    auto createProxy = [&](winrt::hstring const& themeResourceKey) -> Media::SolidColorBrush {
      if (!fe || themeResourceKey.empty()) return nullptr;
      std::wstring xaml = LR"(<SolidColorBrush xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Color="{ThemeResource )";
      xaml += std::wstring(themeResourceKey.c_str());
      xaml += LR"(}"/>)";
      try {
        return Markup::XamlReader::Load(winrt::hstring(xaml)).try_as<Media::SolidColorBrush>();
      } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Failed to create WindhawkBlur theme proxy brush %08X", ex.code());
        return nullptr;
      }
    };
    static std::atomic<unsigned int> s_proxyCounter{0};
    if (!m_tintThemeResourceKey.empty()) {
      if (auto proxyBrush = createProxy(m_tintThemeResourceKey)) {
        auto proxyKey = winrt::hstring(L"__WinDockWindhawkBlurTint_" + std::to_wstring(++s_proxyCounter));
        fe.Resources().Insert(winrt::box_value(proxyKey), proxyBrush);
        m_proxyBrush = proxyBrush;
        m_weakProxyElement = winrt::make_weak(fe);
        m_proxyKey = proxyKey;
        m_proxyBrushColorChangedToken = m_proxyBrush.RegisterPropertyChangedCallback(
            Media::SolidColorBrush::ColorProperty(),
            [weakThis = get_weak()](auto&&, auto&&) {
              if (g_unloading) return;
              if (auto self = weakThis.get()) self->RefreshBrush();
            });
      }
    }
    if (!m_fallbackThemeResourceKey.empty()) {
      if (auto proxyBrush = createProxy(m_fallbackThemeResourceKey)) {
        auto proxyKey = winrt::hstring(L"__WinDockWindhawkBlurFallback_" + std::to_wstring(++s_proxyCounter));
        fe.Resources().Insert(winrt::box_value(proxyKey), proxyBrush);
        m_fallbackProxyBrush = proxyBrush;
        if (!m_weakProxyElement.get()) m_weakProxyElement = winrt::make_weak(fe);
        m_fallbackProxyKey = proxyKey;
        m_fallbackProxyBrushColorChangedToken = m_fallbackProxyBrush.RegisterPropertyChangedCallback(
            Media::SolidColorBrush::ColorProperty(),
            [weakThis = get_weak()](auto&&, auto&&) {
              if (g_unloading) return;
              if (auto self = weakThis.get()) self->RefreshBrush();
            });
      }
    }
    if (m_fallbackColor || !m_fallbackThemeResourceKey.empty()) {
      m_dispatcher = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
      try {
        m_uiSettings = winrt::Windows::UI::ViewManagement::UISettings();
        auto dispatcher = m_dispatcher;
        m_advancedEffectsEnabledChangedToken = m_uiSettings.AdvancedEffectsEnabledChanged(
            [weakThis = get_weak(), dispatcher](auto&&, auto&&) {
              if (g_unloading || !dispatcher) return;
              dispatcher.TryEnqueue([weakThis] {
                if (g_unloading) return;
                if (auto self = weakThis.get()) self->RefreshBrush();
              });
            });
        m_energySaverStatusChangedToken =
            winrt::Windows::System::Power::PowerManager::EnergySaverStatusChanged(
                [weakThis = get_weak(), dispatcher](auto&&, auto&&) {
                  if (g_unloading || !dispatcher) return;
                  dispatcher.TryEnqueue([weakThis] {
                    if (g_unloading) return;
                    if (auto self = weakThis.get()) self->RefreshBrush();
                  });
                });
      } catch (...) {
        Wh_Log(L"Failed to register WindhawkBlur fallback listeners: %08X", winrt::to_hresult());
      }
      LONG regStatus = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Power", 0, KEY_NOTIFY, &m_powerKey);
      if (regStatus == ERROR_SUCCESS) {
        m_regNotifyEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (m_regNotifyEvent) {
          regStatus = RegNotifyChangeKeyValue(m_powerKey, FALSE, REG_NOTIFY_CHANGE_LAST_SET, m_regNotifyEvent, TRUE);
          if (regStatus == ERROR_SUCCESS) {
            if (!RegisterWaitForSingleObject(&m_regWaitHandle, m_regNotifyEvent, OnEnergySaverRegistryChanged, this, INFINITE, WT_EXECUTEINWAITTHREAD)) {
              Wh_Log(L"RegisterWaitForSingleObject failed: %lu", GetLastError());
              m_regWaitHandle = nullptr;
            }
          }
        }
      }
    }
  }
  ~XamlBlurBrush() {
    if (m_regWaitHandle) {
      UnregisterWaitEx(m_regWaitHandle, INVALID_HANDLE_VALUE);
      m_regWaitHandle = nullptr;
    }
    if (m_regNotifyEvent) {
      CloseHandle(m_regNotifyEvent);
      m_regNotifyEvent = nullptr;
    }
    if (m_powerKey) {
      RegCloseKey(m_powerKey);
      m_powerKey = nullptr;
    }
    if (m_proxyBrush && m_proxyBrushColorChangedToken) {
      try {
        m_proxyBrush.UnregisterPropertyChangedCallback(
            Media::SolidColorBrush::ColorProperty(),
            m_proxyBrushColorChangedToken);
      } catch (...) {}
      m_proxyBrushColorChangedToken = 0;
    }
    if (m_fallbackProxyBrush && m_fallbackProxyBrushColorChangedToken) {
      try {
        m_fallbackProxyBrush.UnregisterPropertyChangedCallback(
            Media::SolidColorBrush::ColorProperty(),
            m_fallbackProxyBrushColorChangedToken);
      } catch (...) {}
      m_fallbackProxyBrushColorChangedToken = 0;
    }
    if (m_uiSettings && m_advancedEffectsEnabledChangedToken.value) {
      try { m_uiSettings.AdvancedEffectsEnabledChanged(m_advancedEffectsEnabledChangedToken); } catch (...) {}
      m_advancedEffectsEnabledChangedToken = {};
    }
    if (m_energySaverStatusChangedToken.value) {
      try { winrt::Windows::System::Power::PowerManager::EnergySaverStatusChanged(m_energySaverStatusChangedToken); } catch (...) {}
      m_energySaverStatusChangedToken = {};
    }
    if (auto element = m_weakProxyElement.get()) {
      try {
        if (!m_proxyKey.empty()) element.Resources().Remove(winrt::box_value(m_proxyKey));
        if (!m_fallbackProxyKey.empty()) element.Resources().Remove(winrt::box_value(m_fallbackProxyKey));
      } catch (...) {}
    }
    m_proxyBrush = nullptr;
    m_fallbackProxyBrush = nullptr;
    m_weakProxyElement = nullptr;
    m_dispatcher = nullptr;
  }
  void OnConnected() {
    if (!CompositionBrush()) {
      RefreshThemeTint();
      RefreshFallbackColor();
      CompositionBrush(ShouldUseFallback() ? CreateFallbackBrush() : CreateEffectBrush());
    }
  }
  void OnDisconnected() {
    if (const auto brush = CompositionBrush()) {
      brush.Close();
      CompositionBrush(nullptr);
    }
  }
  // Fork addition: see RebuildWindhawkBlurBackdropsTai. False when the brush
  // isn't drawn anywhere now, so there's nothing to rebuild.
  bool RebuildBackdropTai() {
    if (!CompositionBrush()) return false;
    RefreshBrush();
    return true;
  }
 private:
  static void CALLBACK OnEnergySaverRegistryChanged(PVOID context, BOOLEAN) {
    auto* self = static_cast<XamlBlurBrush*>(context);
    if (g_unloading) return;
    if (self->m_powerKey && self->m_regNotifyEvent) {
      RegNotifyChangeKeyValue(self->m_powerKey, FALSE, REG_NOTIFY_CHANGE_LAST_SET, self->m_regNotifyEvent, TRUE);
    }
    if (self->m_dispatcher) {
      auto weakThis = self->get_weak();
      self->m_dispatcher.TryEnqueue([weakThis] {
        if (g_unloading) return;
        if (auto self = weakThis.get()) self->RefreshBrush();
      });
    }
  }
  void RefreshThemeTint() {
    if (!m_proxyBrush) return;
    m_tint = m_proxyBrush.Color();
    if (m_tintOpacity) m_tint.A = *m_tintOpacity;
  }
  void RefreshFallbackColor() {
    if (!m_fallbackProxyBrush) return;
    m_fallbackColor = m_fallbackProxyBrush.Color();
  }
  bool ShouldUseFallback() const {
    if (!m_fallbackColor && m_fallbackThemeResourceKey.empty()) return false;
    bool energySaverActive = false;
    HKEY key{};
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Power", 0, KEY_QUERY_VALUE, &key) == ERROR_SUCCESS) {
      DWORD value = 0, type = 0, size = sizeof(value);
      if (RegQueryValueExW(key, L"EnergySaverState", nullptr, &type, reinterpret_cast<LPBYTE>(&value), &size) == ERROR_SUCCESS && type == REG_DWORD) {
        energySaverActive = (value == 1);
      }
      RegCloseKey(key);
    }
    if (!energySaverActive) {
      SYSTEM_POWER_STATUS powerStatus{};
      if (GetSystemPowerStatus(&powerStatus) && powerStatus.SystemStatusFlag != 0) energySaverActive = true;
    }
    bool advancedEffectsOff = false;
    if (m_uiSettings) {
      try { advancedEffectsOff = !m_uiSettings.AdvancedEffectsEnabled(); } catch (...) {}
    }
    return energySaverActive || advancedEffectsOff;
  }
  void RefreshBrush() {
    if (const auto brush = CompositionBrush()) {
      brush.Close();
      CompositionBrush(nullptr);
      OnConnected();
    }
  }
  wuc::CompositionBrush CreateFallbackBrush() {
    return m_compositor.CreateColorBrush(m_fallbackColor.value_or(m_tint));
  }
  wuc::CompositionBrush CreateEffectBrush() {
    auto backdropBrush = m_compositor.CreateBackdropBrush();
    constexpr float kLumaR = 0.2126f;
    constexpr float kLumaG = 0.7152f;
    constexpr float kLumaB = 0.0722f;
    auto blurEffect = winrt::make_self<GaussianBlurEffect>();
    blurEffect->Source = wuc::CompositionEffectSourceParameter(L"backdrop");
    blurEffect->BlurAmount = m_blurAmount;
    blurEffect->Name(L"BlurEffect");
    wge::IGraphicsEffectSource topOfStack = *blurEffect;
    if (m_tintSaturation && *m_tintSaturation != 1.0f) {
      float s = std::max(*m_tintSaturation, 0.0f);
      float invS = 1.0f - s;
      auto satMatrix = winrt::make_self<ColorMatrixEffect>();
      satMatrix->Source = topOfStack;
      auto& m = satMatrix->Matrix;
      m[0] = invS * kLumaR + s; m[1] = invS * kLumaR;     m[2] = invS * kLumaR;     m[3] = 0.0f;
      m[4] = invS * kLumaG;     m[5] = invS * kLumaG + s; m[6] = invS * kLumaG;     m[7] = 0.0f;
      m[8] = invS * kLumaB;     m[9] = invS * kLumaB;     m[10] = invS * kLumaB + s; m[11] = 0.0f;
      m[12] = 0.0f;             m[13] = 0.0f;             m[14] = 0.0f;             m[15] = 1.0f;
      satMatrix->Name(L"SaturationEffect");
      topOfStack = *satMatrix;
    }
    if (m_tintLuminosityOpacity && *m_tintLuminosityOpacity > 0.0f) {
      float op = std::clamp(*m_tintLuminosityOpacity, 0.0f, 1.0f);
      float tintLum = (m_tint.R / 255.0f) * kLumaR + (m_tint.G / 255.0f) * kLumaG + (m_tint.B / 255.0f) * kLumaB;
      auto lumMatrix = winrt::make_self<ColorMatrixEffect>();
      lumMatrix->Source = topOfStack;
      auto& m = lumMatrix->Matrix;
      m[0] = 1.0f - (kLumaR * op); m[1] = -(kLumaR * op);       m[2] = -(kLumaR * op);       m[3] = 0.0f;
      m[4] = -(kLumaG * op);       m[5] = 1.0f - (kLumaG * op); m[6] = -(kLumaG * op);       m[7] = 0.0f;
      m[8] = -(kLumaB * op);       m[9] = -(kLumaB * op);       m[10] = 1.0f - (kLumaB * op); m[11] = 0.0f;
      m[12] = 0.0f;                m[13] = 0.0f;                m[14] = 0.0f;                m[15] = 1.0f;
      m[16] = tintLum * op;        m[17] = tintLum * op;        m[18] = tintLum * op;        m[19] = 0.0f;
      lumMatrix->Name(L"LuminosityBlend");
      topOfStack = *lumMatrix;
    }
    if (m_inversionAmount && *m_inversionAmount > 0.0f) {
      float inv = std::clamp(*m_inversionAmount, 0.0f, 1.0f);
      float scale = 1.0f - (2.0f * inv);
      auto inversionMatrix = winrt::make_self<ColorMatrixEffect>();
      inversionMatrix->Source = topOfStack;
      auto& m = inversionMatrix->Matrix;
      m[0] = scale; m[1] = 0.0f;  m[2] = 0.0f;  m[3] = 0.0f;
      m[4] = 0.0f;  m[5] = scale; m[6] = 0.0f;  m[7] = 0.0f;
      m[8] = 0.0f;  m[9] = 0.0f;  m[10] = scale; m[11] = 0.0f;
      m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
      m[16] = inv;  m[17] = inv;  m[18] = inv;  m[19] = 0.0f;
      inversionMatrix->ClampOutput = true;
      inversionMatrix->Name(L"InversionEffect");
      topOfStack = *inversionMatrix;
    }
    auto floodEffect = winrt::make_self<FloodEffect>();
    floodEffect->Color = m_tint;
    floodEffect->Name(L"FloodEffect");
    auto compositeEffect = winrt::make_self<CompositeEffect>();
    compositeEffect->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
    compositeEffect->Sources.push_back(topOfStack);
    compositeEffect->Sources.push_back(*floodEffect);
    auto factory = m_compositor.CreateEffectFactory(*compositeEffect);
    auto brush = factory.CreateBrush();
    brush.SetSourceParameter(L"backdrop", backdropBrush);
    return brush;
  }
  wuc::Compositor m_compositor{nullptr};
  float m_blurAmount = 30.0f;
  winrt::Windows::UI::Color m_tint{};
  std::optional<uint8_t> m_tintOpacity;
  winrt::hstring m_tintThemeResourceKey;
  std::optional<float> m_tintLuminosityOpacity;
  std::optional<float> m_tintSaturation;
  std::optional<float> m_inversionAmount;
  std::optional<winrt::Windows::UI::Color> m_fallbackColor;
  winrt::hstring m_fallbackThemeResourceKey;
  Media::SolidColorBrush m_proxyBrush{nullptr};
  Media::SolidColorBrush m_fallbackProxyBrush{nullptr};
  winrt::weak_ref<FrameworkElement> m_weakProxyElement;
  winrt::hstring m_proxyKey;
  winrt::hstring m_fallbackProxyKey;
  winrt::Windows::UI::ViewManagement::UISettings m_uiSettings{nullptr};
  int64_t m_proxyBrushColorChangedToken{};
  int64_t m_fallbackProxyBrushColorChangedToken{};
  winrt::event_token m_advancedEffectsEnabledChangedToken{};
  winrt::event_token m_energySaverStatusChangedToken{};
  winrt::Windows::System::DispatcherQueue m_dispatcher{nullptr};
  HKEY m_powerKey{nullptr};
  HANDLE m_regNotifyEvent{nullptr};
  HANDLE m_regWaitHandle{nullptr};
};
// Fork addition: every WindhawkBlur brush made, so that
// RebuildWindhawkBlurBackdropsTai can find the live ones. Weak references:
// the taskbars' fills own the brushes.
static std::mutex g_windhawkBlurBrushesMutexTai;
static std::vector<winrt::weak_ref<XamlBlurBrush>> g_windhawkBlurBrushesTai;
void RegisterWindhawkBlurBrushTai(winrt::weak_ref<XamlBlurBrush> brush) {
  std::lock_guard<std::mutex> lock(g_windhawkBlurBrushesMutexTai);
  auto& brushes = g_windhawkBlurBrushesTai;
  brushes.erase(std::remove_if(brushes.begin(), brushes.end(),
                               [](auto const& weak) { return !weak.get(); }),
                brushes.end());
  brushes.push_back(std::move(brush));
}
// Fork addition: gives every live WindhawkBlur brush a new backdrop brush, on
// the taskbar thread (where the brushes are made and drawn). A taskbar's blur
// can get black from DWM instead of the desktop behind it and keep showing
// that (see FlyoutHideWatcherThreadTai); a new backdrop brush starts over.
// Returns how many brushes were rebuilt.
size_t RebuildWindhawkBlurBackdropsTai() {
  if (g_unloading) return 0;
  std::vector<winrt::com_ptr<XamlBlurBrush>> liveBrushes;
  {
    std::lock_guard<std::mutex> lock(g_windhawkBlurBrushesMutexTai);
    auto& brushes = g_windhawkBlurBrushesTai;
    for (auto it = brushes.begin(); it != brushes.end();) {
      if (auto strong = it->get()) {
        liveBrushes.push_back(std::move(strong));
        ++it;
      } else {
        it = brushes.erase(it);
      }
    }
  }
  size_t rebuilt = 0;
  for (auto const& brush : liveBrushes) {
    try {
      if (brush->RebuildBackdropTai()) rebuilt++;
    } catch (...) {
      Wh_Log(L"[Backdrop] rebuilding a blur brush failed: %08X", winrt::to_hresult());
    }
  }
  return rebuilt;
}
std::wstring TrimWide(std::wstring value) {
  const auto start = value.find_first_not_of(L" \t\r\n");
  if (start == std::wstring::npos) return L"";
  const auto end = value.find_last_not_of(L" \t\r\n");
  return value.substr(start, end - start + 1);
}
struct ParsedWindhawkColorSetting {
  winrt::Windows::UI::Color color;
  std::wstring themeResourceKey;
};
ParsedWindhawkColorSetting ParseWindhawkColorSetting(std::wstring value, winrt::Windows::UI::Color fallbackColor) {
  value = TrimWide(std::move(value));
  constexpr std::wstring_view prefix = L"{ThemeResource ";
  if (value.size() > prefix.size() + 1 && value.rfind(prefix, 0) == 0 && value.back() == L'}') {
    auto key = TrimWide(value.substr(prefix.size(), value.size() - prefix.size() - 1));
    if (!key.empty()) return {fallbackColor, key};
  }
  if (!value.empty() && value[0] == L'#') value.erase(value.begin());
  if (value.size() == 6 || value.size() == 8) {
    try {
      const unsigned long parsed = std::stoul(value, nullptr, 16);
      if (value.size() == 8) {
        return {winrt::Windows::UI::Color{static_cast<uint8_t>((parsed >> 24) & 0xFF), static_cast<uint8_t>((parsed >> 16) & 0xFF), static_cast<uint8_t>((parsed >> 8) & 0xFF), static_cast<uint8_t>(parsed & 0xFF)}, L""};
      }
      return {winrt::Windows::UI::Color{255, static_cast<uint8_t>((parsed >> 16) & 0xFF), static_cast<uint8_t>((parsed >> 8) & 0xFF), static_cast<uint8_t>(parsed & 0xFF)}, L""};
    } catch (...) {
    }
  }
  return {fallbackColor, L""};
}
bool ShouldUseSolidTaskbarBackgroundFill() {
  std::lock_guard<std::recursive_mutex> settingsLock(g_settingsMutex);
  return g_settings.userDefinedDisableCustomBlurBackground ||
         g_settings.userDefinedTaskbarBackgroundTint >= 100 ||
         g_settings.userDefinedTaskbarBackgroundBlurAmount == 0 ||
         g_settings.userDefinedTaskbarBackgroundInversion >= 100;
}
Media::Brush CreateSolidBackgroundBrushFromSetting(ParsedWindhawkColorSetting const& setting) {
  if (!setting.themeResourceKey.empty()) {
    std::wstring xaml = LR"(<SolidColorBrush xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" Color="{ThemeResource )";
    xaml += setting.themeResourceKey;
    xaml += LR"(}"/>)";
    try {
      if (auto themeBrush = Markup::XamlReader::Load(winrt::hstring(xaml)).try_as<Media::SolidColorBrush>()) {
        return themeBrush;
      }
    } catch (winrt::hresult_error const& ex) {
      Wh_Log(L"Failed to create solid background theme brush %08X", ex.code());
    }
  }
  auto solidBrush = Media::SolidColorBrush();
  solidBrush.Color(setting.color);
  return solidBrush;
}
// Fork addition: the fill and opacity Windows had on BackgroundFill before the
// mod first replaced them, kept per taskbar so that turning the mod off puts
// back exactly those values. Upstream cleared the values instead, which only
// brings back a value from a style or template; with the newer taskbar layout
// (see GetTrayItemFrameTai) Windows sets the fill on the element itself, so
// clearing it left the taskbar without a background, even when the mod had
// never replaced the fill. Only used on the taskbar thread, which all taskbars
// share.
struct BackgroundFillOriginalTai {
  winrt::weak_ref<winrt::Windows::UI::Xaml::Shapes::Rectangle> rectangle;
  // ReadLocalValue results: DependencyProperty::UnsetValue() when Windows had
  // no value on the element itself.
  winrt::Windows::Foundation::IInspectable fill{nullptr};
  winrt::Windows::Foundation::IInspectable opacity{nullptr};
  // The fill the mod set last, to tell when Windows has replaced it since.
  uintptr_t modFillIdentity = 0;
  // Put back already; kept so that clearing again leaves Windows' values.
  bool restored = false;
};
[[clang::no_destroy]] std::optional<std::vector<BackgroundFillOriginalTai>>
    g_backgroundFillOriginalsTai{std::in_place};
uintptr_t ObjectIdentityTai(winrt::Windows::Foundation::IInspectable const& object) {
  if (!object) return 0;
  return reinterpret_cast<uintptr_t>(
      winrt::get_abi(object.try_as<winrt::Windows::Foundation::IUnknown>()));
}
std::wstring DescribeLocalValueTai(winrt::Windows::Foundation::IInspectable const& value) {
  if (value == DependencyProperty::UnsetValue()) return L"none";
  if (!value) return L"null";
  if (auto number = value.try_as<winrt::Windows::Foundation::IReference<double>>()) {
    return std::to_wstring(number.Value());
  }
  return std::wstring(winrt::get_class_name(value));
}
BackgroundFillOriginalTai* FindBackgroundFillOriginalTai(
    winrt::Windows::UI::Xaml::Shapes::Rectangle const& rectangle) {
  if (!g_backgroundFillOriginalsTai) return nullptr;
  for (auto& original : *g_backgroundFillOriginalsTai) {
    if (original.rectangle.get() == rectangle) return &original;
  }
  return nullptr;
}
// Call before the mod sets its own fill or opacity. Returns false if the
// values couldn't be saved; the mod then leaves the fill alone.
bool RememberBackgroundFillOriginalTai(
    winrt::Windows::UI::Xaml::Shapes::Rectangle const& rectangle) {
  if (!g_backgroundFillOriginalsTai) return false;
  auto& originals = *g_backgroundFillOriginalsTai;
  originals.erase(
      std::remove_if(originals.begin(), originals.end(),
                     [](BackgroundFillOriginalTai const& original) {
                       return !original.rectangle.get();
                     }),
      originals.end());
  auto fill = rectangle.ReadLocalValue(
      winrt::Windows::UI::Xaml::Shapes::Shape::FillProperty());
  auto* original = FindBackgroundFillOriginalTai(rectangle);
  if (original && !original->restored) {
    if (ObjectIdentityTai(fill) != original->modFillIdentity) {
      original->fill = fill;
      Wh_Log(L"[BackgroundFill] Windows replaced the fill; saved it again: %s",
             DescribeLocalValueTai(fill).c_str());
    }
    return true;
  }
  if (!original) {
    originals.emplace_back();
    original = &originals.back();
    original->rectangle = winrt::make_weak(rectangle);
  }
  original->fill = fill;
  original->opacity = rectangle.ReadLocalValue(UIElement::OpacityProperty());
  original->modFillIdentity = 0;
  original->restored = false;
  Wh_Log(L"[BackgroundFill] saved the stock fill (%s) and opacity (%s)",
         DescribeLocalValueTai(original->fill).c_str(),
         DescribeLocalValueTai(original->opacity).c_str());
  return true;
}
void NoteBackgroundFillSetByModTai(
    winrt::Windows::UI::Xaml::Shapes::Rectangle const& rectangle) {
  if (auto* original = FindBackgroundFillOriginalTai(rectangle)) {
    original->modFillIdentity = ObjectIdentityTai(rectangle.ReadLocalValue(
        winrt::Windows::UI::Xaml::Shapes::Shape::FillProperty()));
  }
}
void RestoreLocalValueTai(DependencyObject const& object,
                          DependencyProperty const& property,
                          winrt::Windows::Foundation::IInspectable const& value) {
  if (value == DependencyProperty::UnsetValue()) {
    object.ClearValue(property);
    return;
  }
  try {
    // A binding is read as the expression that carries it out, which can't be
    // set as a value.
    if (auto expression = value.try_as<Data::BindingExpression>()) {
      Data::BindingOperations::SetBinding(object, property,
                                          expression.ParentBinding());
      return;
    }
    object.SetValue(property, value);
  } catch (...) {
    object.ClearValue(property);
  }
}
void ClearWindhawkBlurFromBackgroundFill(FrameworkElement const& backgroundFillChild) {
  if (!backgroundFillChild) return;
  auto rectangle = backgroundFillChild.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>();
  if (!rectangle) {
    return;
  }
  try {
    // Fork addition: see BackgroundFillOriginalTai. Nothing to undo when the
    // mod never set this fill or has already put Windows' values back.
    auto* original = FindBackgroundFillOriginalTai(rectangle);
    if (!original || original->restored) {
      return;
    }
    // Do not leave a mod-implemented XamlCompositionBrushBase attached to
    // Explorer's XAML tree while Windhawk unloads/reloads this DLL.
    // Otherwise Explorer can later call into the old brush object's vtable after
    // the module that implemented it has been unloaded.
    auto oldFill = rectangle.Fill();
    rectangle.Fill(Media::Brush{nullptr});
    RestoreLocalValueTai(rectangle,
                         winrt::Windows::UI::Xaml::Shapes::Shape::FillProperty(),
                         original->fill);
    RestoreLocalValueTai(rectangle, UIElement::OpacityProperty(),
                         original->opacity);
    original->restored = true;
    original->modFillIdentity = 0;
    Wh_Log(L"[BackgroundFill] put back the stock fill (%s) and opacity (%s)",
           DescribeLocalValueTai(original->fill).c_str(),
           DescribeLocalValueTai(original->opacity).c_str());
    oldFill = nullptr;
  } catch (winrt::hresult_error const& ex) {
    Wh_Log(L"WindhawkBlur cleanup failed %08X: %s", ex.code(), ex.message().c_str());
  } catch (...) {
    Wh_Log(L"WindhawkBlur cleanup failed: %08X", winrt::to_hresult());
  }
}
// Fork addition: on unload, after the last style pass, puts back the fill of
// any taskbar that pass didn't reach (see BackgroundFillOriginalTai) and
// releases the saved values while still on the taskbar thread.
void RestoreBackgroundFillOriginalsTai() {
  if (!g_backgroundFillOriginalsTai) return;
  std::vector<winrt::weak_ref<winrt::Windows::UI::Xaml::Shapes::Rectangle>> rectangles;
  for (auto const& original : *g_backgroundFillOriginalsTai) {
    rectangles.push_back(original.rectangle);
  }
  for (auto const& weakRectangle : rectangles) {
    try {
      if (auto rectangle = weakRectangle.get()) {
        ClearWindhawkBlurFromBackgroundFill(rectangle);
      }
    } catch (...) {
    }
  }
  g_backgroundFillOriginalsTai.reset();
}
bool ApplyWindhawkBlurToBackgroundFill(FrameworkElement const& backgroundFillChild) {
  if (!backgroundFillChild) return false;
  std::lock_guard<std::recursive_mutex> settingsLock(g_settingsMutex);
  auto rectangle = backgroundFillChild.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>();
  if (!rectangle) {
    Wh_Log(L"WindhawkBlur: BackgroundFill is not a Rectangle");
    return false;
  }
  if (g_unloading) {
    ClearWindhawkBlurFromBackgroundFill(backgroundFillChild);
    return false;
  }
  // Fork addition: see BackgroundFillOriginalTai. Without the saved values
  // the mod couldn't put the fill back, so it leaves the fill alone.
  bool rememberedOriginal = false;
  try {
    rememberedOriginal = RememberBackgroundFillOriginalTai(rectangle);
  } catch (...) {
    Wh_Log(L"[BackgroundFill] saving the stock fill failed: %08X", winrt::to_hresult());
  }
  if (!rememberedOriginal) {
    return false;
  }
  const float backgroundOpacity = std::clamp(g_settings.userDefinedTaskbarBackgroundOpacity / 100.0f, 0.0f, 1.0f);
  rectangle.Opacity(backgroundOpacity);
  auto fallbackSetting = ParseWindhawkColorSetting(
      g_settings.userDefinedTaskbarBackgroundFallbackColor,
      winrt::Windows::UI::Color{255, 32, 32, 32});
  const bool useSolidBackground = ShouldUseSolidTaskbarBackgroundFill();
  try {
    auto oldFill = rectangle.Fill();
    rectangle.Fill(Media::Brush{nullptr});
    oldFill = nullptr;
    // Fork addition: noted after each change of the fill, so a failure below
    // isn't taken for Windows replacing it (see BackgroundFillOriginalTai).
    NoteBackgroundFillSetByModTai(rectangle);
    if (useSolidBackground) {
      rectangle.Fill(CreateSolidBackgroundBrushFromSetting(fallbackSetting));
    } else {
      auto tintSetting = ParseWindhawkColorSetting(
          g_settings.userDefinedTaskbarBackgroundTintColor,
          winrt::Windows::UI::Color{0, 255, 255, 255});
      const float tintOpacity = std::clamp(g_settings.userDefinedTaskbarBackgroundTint / 100.0f, 0.0f, 1.0f);
      const auto tintAlpha = static_cast<uint8_t>(std::round(tintOpacity * 255.0f));
      tintSetting.color.A = tintAlpha;
      const float luminosityOpacity = std::clamp(g_settings.userDefinedTaskbarBackgroundLuminosity / 100.0f, 0.0f, 1.0f);
      const float saturation = std::clamp(g_settings.userDefinedTaskbarBackgroundTintSaturation / 100.0f, 0.0f, 5.0f);
      const float inversion = std::clamp(g_settings.userDefinedTaskbarBackgroundInversion / 100.0f, 0.0f, 1.0f);
      auto blurBrush = winrt::make<XamlBlurBrush>(
          rectangle,
          static_cast<float>(g_settings.userDefinedTaskbarBackgroundBlurAmount),
          tintSetting.color,
          std::optional<uint8_t>(tintAlpha),
          winrt::hstring(tintSetting.themeResourceKey),
          std::optional<float>(luminosityOpacity),
          std::optional<float>(saturation),
          inversion > 0.0f ? std::optional<float>(inversion) : std::nullopt,
          fallbackSetting.themeResourceKey.empty() ? std::optional<winrt::Windows::UI::Color>(fallbackSetting.color) : std::nullopt,
          winrt::hstring(fallbackSetting.themeResourceKey));
      rectangle.Fill(blurBrush);
    }
    NoteBackgroundFillSetByModTai(rectangle);
    return true;
  } catch (winrt::hresult_error const& ex) {
    Wh_Log(L"WindhawkBlur failed %08X: %s", ex.code(), ex.message().c_str());
  } catch (...) {
    Wh_Log(L"WindhawkBlur failed: %08X", winrt::to_hresult());
  }
  return false;
}
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
/////      .___________.     ___       __        /////
/////      |           |    /   \     |  |       /////
/////      `---|  |----`   /  ^  \    |  |       /////
/////          |  |       /  /_\  \   |  |       /////
/////          |  |      /  _____  \  |  |       /////
/////          |__|     /__/     \__\ |__|       /////
/////                                            /////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
#include <dwmapi.h>
#include <chrono>
#include <string>
#include <regex>
#include <sstream>
#include <algorithm>
#include <unordered_map>
#include <limits>
#include <utility>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <functional>
#include <list>
#include <optional>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>
#include <commctrl.h>
#include <roapi.h>
#include <winstring.h>
#include <string_view>
#include <vector>
#include <atomic>
#include <cmath>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Search.h>
#include <thread>
#include <windows.h>
#include <psapi.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <mutex>
#include <condition_variable>
#include <memory>
using namespace winrt::Windows::UI::Xaml;
#ifndef HSHELL_GETMINRECT
#define HSHELL_GETMINRECT 5
#endif
struct SHELLHOOKINFO_TAI {
  HWND hwnd;
  RECT rc;
};
struct MinimizeAnimationMeasuredButtonTai {
  RECT visibleRectPx{};
  std::wstring matchName;
};
struct MinimizeAnimationCorrectionTai {
  double layoutOffsetXDip{0.0};
  double visualScale{1.0};
  double scaleCenterXDip{0.0};
  double rasterizationScale{1.0};
  RECT monitorRect{};
  RECT clampXRect{};
  bool hasClampXRect{false};
  std::vector<MinimizeAnimationMeasuredButtonTai> measuredButtons;
};
static std::mutex g_minimizeAnimationCorrectionMutexTai;
static std::unordered_map<
    std::wstring,
    std::shared_ptr<const MinimizeAnimationCorrectionTai>>
    g_minimizeAnimationCorrectionByMonitorNameTai;
static std::atomic_bool g_minimizeAnimationCorrectionReadyTai{false};
static std::atomic_bool g_minimizeAnimationCorrectionUninitializingTai{false};
static thread_local LPARAM g_minimizeAnimationLastCorrectedLParamTai = 0;
static thread_local HWND g_minimizeAnimationLastCorrectedHwndTai = nullptr;
static thread_local RECT g_minimizeAnimationLastCorrectedRawTai{};
static thread_local DWORD g_minimizeAnimationLastCorrectedTickTai = 0;
using SendMessageW_t = LRESULT(WINAPI*)(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
static SendMessageW_t SendMessageW_OriginalTai = nullptr;
static bool ReadShellHookInfoTai(LPARAM lParam, SHELLHOOKINFO_TAI* shellHookInfo) {
  if (!lParam || !shellHookInfo) {
    return false;
  }
#if defined(_MSC_VER)
  __try {
    *shellHookInfo = *reinterpret_cast<const SHELLHOOKINFO_TAI*>(lParam);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
#else
  *shellHookInfo = *reinterpret_cast<const SHELLHOOKINFO_TAI*>(lParam);
#endif
  return true;
}
static bool WriteShellHookRectTai(LPARAM lParam, const RECT& rect) {
  if (!lParam) {
    return false;
  }
#if defined(_MSC_VER)
  __try {
    reinterpret_cast<SHELLHOOKINFO_TAI*>(lParam)->rc = rect;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
#else
  reinterpret_cast<SHELLHOOKINFO_TAI*>(lParam)->rc = rect;
#endif
  return true;
}
static bool GetMonitorRectByNameTai(const std::wstring& monitorName, RECT* rect) {
  if (!rect || monitorName.empty()) {
    return false;
  }
  struct EnumContext {
    const std::wstring* monitorName;
    RECT* rect;
    bool found;
  } context{&monitorName, rect, false};
  EnumDisplayMonitors(
      nullptr,
      nullptr,
      [](HMONITOR monitor, HDC, LPRECT, LPARAM lParam) -> BOOL {
        auto* context = reinterpret_cast<EnumContext*>(lParam);
        if (!context || !context->monitorName || !context->rect) {
          return TRUE;
        }
        MONITORINFOEXW monitorInfo{};
        monitorInfo.cbSize = sizeof(monitorInfo);
        if (GetMonitorInfoW(monitor, &monitorInfo) &&
            _wcsicmp(monitorInfo.szDevice, context->monitorName->c_str()) == 0) {
          *context->rect = monitorInfo.rcMonitor;
          context->found = true;
          return FALSE;
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&context));
  return context.found;
}
static int RectWidthTai(const RECT& rect) {
  return rect.right - rect.left;
}
static int ClampIntTai(int value, int minValue, int maxValue) {
  if (value < minValue) {
    return minValue;
  }
  if (value > maxValue) {
    return maxValue;
  }
  return value;
}
static void ClampRectCenterXToBoundsTai(RECT* rect, const RECT& bounds) {
  if (!rect || IsRectEmpty(rect) || IsRectEmpty(&bounds)) {
    return;
  }
  const int width = std::max(1, RectWidthTai(*rect));
  const int currentCenterX = rect->left + width / 2;
  int minCenterX = bounds.left + width / 2;
  int maxCenterX = bounds.right - width / 2;
  if (minCenterX > maxCenterX) {
    minCenterX = maxCenterX = (bounds.left + bounds.right) / 2;
  }
  const int newCenterX = ClampIntTai(currentCenterX, minCenterX, maxCenterX);
  OffsetRect(rect, newCenterX - currentCenterX, 0);
}
static std::wstring TrimTai(const std::wstring& value) {
  const auto first = value.find_first_not_of(L" \t\r\n");
  if (first == std::wstring::npos) {
    return L"";
  }
  const auto last = value.find_last_not_of(L" \t\r\n");
  return value.substr(first, last - first + 1);
}
static std::wstring GetWindowTextSafeTai(HWND hwnd) {
  if (!hwnd || !IsWindow(hwnd)) {
    return L"";
  }
  int length = GetWindowTextLengthW(hwnd);
  if (length <= 0 || length > 32767) {
    return L"";
  }
  std::wstring text(static_cast<size_t>(length) + 1, L'\0');
  int copied = GetWindowTextW(hwnd, text.data(), length + 1);
  if (copied <= 0) {
    return L"";
  }
  text.resize(static_cast<size_t>(copied));
  return TrimTai(text);
}
static std::wstring StripExeExtensionTai(std::wstring value) {
  value = TrimTai(value);
  if (value.size() > 4 && _wcsicmp(value.c_str() + value.size() - 4, L".exe") == 0) {
    value.resize(value.size() - 4);
  }
  return value;
}
static bool TryGetTargetWindowProcessBaseNameTai(HWND hwnd, std::wstring* processBaseName) {
  if (!hwnd || !processBaseName || !IsWindow(hwnd)) {
    return false;
  }
  DWORD processId = 0;
  GetWindowThreadProcessId(hwnd, &processId);
  if (!processId) {
    return false;
  }
  std::wstring processName = StripExeExtensionTai(GetProcessFileName(processId));
  if (processName.empty()) {
    return false;
  }
  *processBaseName = processName;
  return true;
}
static bool IsUsableMeasuredButtonRectTai(const RECT& rect) {
  return rect.right > rect.left && rect.bottom > rect.top;
}
static bool TextEqualsOrdinalIgnoreCaseTai(
    std::wstring_view left,
    std::wstring_view right) {
  if (left.size() != right.size() ||
      left.size() > static_cast<size_t>(std::numeric_limits<int>::max())) {
    return false;
  }
  return CompareStringOrdinal(
             left.data(),
             static_cast<int>(left.size()),
             right.data(),
             static_cast<int>(right.size()),
             TRUE) == CSTR_EQUAL;
}
static bool TextContainsOrdinalIgnoreCaseTai(
    std::wstring_view haystack,
    std::wstring_view needle) {
  if (haystack.empty() || needle.empty() || needle.size() > haystack.size() ||
      needle.size() > static_cast<size_t>(std::numeric_limits<int>::max())) {
    return false;
  }
  const int needleLength = static_cast<int>(needle.size());
  const size_t lastStart = haystack.size() - needle.size();
  for (size_t start = 0; start <= lastStart; ++start) {
    if (CompareStringOrdinal(
            haystack.data() + start,
            needleLength,
            needle.data(),
            needleLength,
            TRUE) == CSTR_EQUAL) {
      return true;
    }
  }
  return false;
}
static const MinimizeAnimationMeasuredButtonTai* FindMeasuredButtonForTargetWindowTai(
    HWND targetWindow,
    const RECT& currentRect,
    const MinimizeAnimationCorrectionTai& correction,
    int* matchTier) {
  if (!targetWindow || !IsWindow(targetWindow) || correction.measuredButtons.empty()) {
    return nullptr;
  }
  if (matchTier) {
    *matchTier = 0;
  }
  const std::wstring title = GetWindowTextSafeTai(targetWindow);
  const int currentCenterX = currentRect.left + std::max(1, RectWidthTai(currentRect)) / 2;
  const MinimizeAnimationMeasuredButtonTai* best = nullptr;
  int bestTier = 0;
  LONG bestDistance = LONG_MAX;
  auto considerButton = [&](const MinimizeAnimationMeasuredButtonTai& button,
                            int tier) {
    if (tier <= 0) {
      return;
    }
    const int buttonCenterX = button.visibleRectPx.left + RectWidthTai(button.visibleRectPx) / 2;
    const LONG distance = buttonCenterX >= currentCenterX ? buttonCenterX - currentCenterX : currentCenterX - buttonCenterX;
    if (!best || tier > bestTier || (tier == bestTier && distance < bestDistance)) {
      best = &button;
      bestTier = tier;
      bestDistance = distance;
    }
  };
  if (!title.empty()) {
    for (const auto& button : correction.measuredButtons) {
      if (!IsUsableMeasuredButtonRectTai(button.visibleRectPx) ||
          button.matchName.empty()) {
        continue;
      }
      if (TextEqualsOrdinalIgnoreCaseTai(button.matchName, title)) {
        considerButton(button, 3);
      } else if (
          TextContainsOrdinalIgnoreCaseTai(button.matchName, title) ||
          TextContainsOrdinalIgnoreCaseTai(title, button.matchName)) {
        considerButton(button, 2);
      }
    }
  }
  if (best) {
    if (matchTier) {
      *matchTier = bestTier;
    }
    return best;
  }
  std::wstring processBaseName;
  if (!TryGetTargetWindowProcessBaseNameTai(
          targetWindow,
          &processBaseName)) {
    return nullptr;
  }
  for (const auto& button : correction.measuredButtons) {
    if (!IsUsableMeasuredButtonRectTai(button.visibleRectPx) ||
        button.matchName.empty()) {
      continue;
    }
    if (TextContainsOrdinalIgnoreCaseTai(
            button.matchName,
            processBaseName)) {
      considerButton(button, 1);
    }
  }
  if (matchTier) {
    *matchTier = bestTier;
  }
  return best;
}
static bool TryUseMeasuredTaskbarButtonRectTai(
    HWND targetWindow,
    RECT* rect,
    const MinimizeAnimationCorrectionTai& correction,
    int* matchTier) {
  if (!rect || correction.measuredButtons.empty()) {
    return false;
  }
  const auto* button = FindMeasuredButtonForTargetWindowTai(targetWindow, *rect, correction, matchTier);
  if (!button || !IsUsableMeasuredButtonRectTai(button->visibleRectPx)) {
    return false;
  }
  rect->left = button->visibleRectPx.left;
  rect->right = button->visibleRectPx.right;
  return true;
}
static LONG TransformMinimizeRectXTai(LONG xPx, const MinimizeAnimationCorrectionTai& correction) {
  const double dpiScale = std::max(0.01, correction.rasterizationScale);
  double xDip = (static_cast<double>(xPx) - static_cast<double>(correction.monitorRect.left)) / dpiScale;
  // First apply the RootGrid translation that visually brings the virtual
  // taskbar surface back to the real screen, then apply the same island scale.
  xDip += correction.layoutOffsetXDip;
  xDip = correction.scaleCenterXDip + ((xDip - correction.scaleCenterXDip) * correction.visualScale);
  return static_cast<LONG>(std::lround(static_cast<double>(correction.monitorRect.left) + xDip * dpiScale));
}
static std::shared_ptr<const MinimizeAnimationCorrectionTai>
GetMinimizeAnimationCorrectionForWindowTai(HWND targetWindow) {
  if (!targetWindow ||
      !g_minimizeAnimationCorrectionReadyTai.load(std::memory_order_acquire) ||
      g_minimizeAnimationCorrectionUninitializingTai.load(std::memory_order_acquire)) {
    return nullptr;
  }
  if (!IsWindow(targetWindow)) {
    return nullptr;
  }
  HMONITOR monitor = MonitorFromWindow(targetWindow, MONITOR_DEFAULTTONEAREST);
  if (!monitor) {
    return nullptr;
  }
  const std::wstring monitorName = GetMonitorName(monitor);
  if (monitorName.empty()) {
    return nullptr;
  }
  std::lock_guard<std::mutex> lock(g_minimizeAnimationCorrectionMutexTai);
  auto it = g_minimizeAnimationCorrectionByMonitorNameTai.find(monitorName);
  if (it == g_minimizeAnimationCorrectionByMonitorNameTai.end()) {
    return nullptr;
  }
  return it->second;
}
static bool WasMinimizeAnimationPayloadAlreadyCorrectedTai(
    LPARAM lParam,
    const SHELLHOOKINFO_TAI& shellHookInfo) {
  if (!lParam) {
    return false;
  }
  if (g_minimizeAnimationLastCorrectedLParamTai != lParam ||
      g_minimizeAnimationLastCorrectedHwndTai != shellHookInfo.hwnd ||
      !EqualRect(&g_minimizeAnimationLastCorrectedRawTai, &shellHookInfo.rc)) {
    return false;
  }
  return GetTickCount() - g_minimizeAnimationLastCorrectedTickTai < 1000;
}
static void RememberMinimizeAnimationCorrectedPayloadTai(
    LPARAM lParam,
    const SHELLHOOKINFO_TAI& shellHookInfo) {
  if (!lParam) {
    return;
  }
  g_minimizeAnimationLastCorrectedLParamTai = lParam;
  g_minimizeAnimationLastCorrectedHwndTai = shellHookInfo.hwnd;
  g_minimizeAnimationLastCorrectedRawTai = shellHookInfo.rc;
  g_minimizeAnimationLastCorrectedTickTai = GetTickCount();
}
static SHORT SignedLowWordTai(LONG value) {
  return static_cast<SHORT>(static_cast<WORD>(value & 0xFFFF));
}
static SHORT SignedHighWordTai(LONG value) {
  return static_cast<SHORT>(static_cast<WORD>((static_cast<DWORD>(value) >> 16) & 0xFFFF));
}
static LONG PackSignedPointTai(LONG x, LONG y) {
  return static_cast<LONG>((static_cast<DWORD>(static_cast<WORD>(y)) << 16) |
                           static_cast<DWORD>(static_cast<WORD>(x)));
}
static bool TryDecodePackedMinimizeRectTai(const SHELLHOOKINFO_TAI& shellHookInfo, RECT* decodedRect) {
  if (!decodedRect) {
    return false;
  }
  // On recent Windows 11 builds, the SHELLHOOKINFO rc for HSHELL_GETMINRECT can
  // arrive as two packed POINTS rather than a normal RECT:
  //   rc.left = MAKELONG(left, top)
  //   rc.top  = MAKELONG(right, bottom)
  //   rc.right/rc.bottom = 0
  // Example raw log: rc=(87304471,93399320,0,0)
  // Decoded: (10519,1332,10520,1425)
  if (shellHookInfo.rc.right != 0 || shellHookInfo.rc.bottom != 0) {
    return false;
  }
  RECT candidate{};
  candidate.left = SignedLowWordTai(shellHookInfo.rc.left);
  candidate.top = SignedHighWordTai(shellHookInfo.rc.left);
  candidate.right = SignedLowWordTai(shellHookInfo.rc.top);
  candidate.bottom = SignedHighWordTai(shellHookInfo.rc.top);
  if (candidate.right < candidate.left) {
    std::swap(candidate.left, candidate.right);
  }
  if (candidate.bottom < candidate.top) {
    std::swap(candidate.top, candidate.bottom);
  }
  if (candidate.left == 0 && candidate.top == 0 &&
      candidate.right == 0 && candidate.bottom == 0) {
    return false;
  }
  // The packed format is often point-like or very narrow, so do not reject
  // small widths. Only reject obviously unusable vertical geometry.
  if (candidate.bottom <= candidate.top) {
    return false;
  }
  *decodedRect = candidate;
  return true;
}
static RECT EncodePackedMinimizeRectTai(const RECT& rect) {
  RECT encoded{};
  encoded.left = PackSignedPointTai(rect.left, rect.top);
  encoded.top = PackSignedPointTai(rect.right, rect.bottom);
  encoded.right = 0;
  encoded.bottom = 0;
  return encoded;
}
static void CorrectMinimizeAnimationRectTai(HWND targetWindow, RECT* rect) {
  if (!targetWindow || !rect || IsRectEmpty(rect)) {
    return;
  }
  auto correction =
      GetMinimizeAnimationCorrectionForWindowTai(targetWindow);
  if (!correction) {
    return;
  }
  RECT before = *rect;
  LONG transformedLeft = TransformMinimizeRectXTai(rect->left, *correction);
  LONG transformedRight = TransformMinimizeRectXTai(rect->right, *correction);
  if (transformedRight < transformedLeft) {
    std::swap(transformedLeft, transformedRight);
  }
  rect->left = transformedLeft;
  rect->right = transformedRight;
  int measuredMatchTier = 0;
  const bool usedMeasuredButtonRect =
      TryUseMeasuredTaskbarButtonRectTai(
          targetWindow,
          rect,
          *correction,
          &measuredMatchTier);
  if (correction->hasClampXRect) {
    ClampRectCenterXToBoundsTai(rect, correction->clampXRect);
  }
  if (!EqualRect(&before, rect)) {
    Wh_Log(L"[MinRectFix] hwnd=%p before=(%ld,%ld,%ld,%ld) after=(%ld,%ld,%ld,%ld) mode=%s matchTier=%d offsetDip=%.2f scale=%.4f centerDip=%.2f dpiScale=%.3f measuredButtons=%zu",
           targetWindow,
           before.left,
           before.top,
           before.right,
           before.bottom,
           rect->left,
           rect->top,
           rect->right,
           rect->bottom,
           usedMeasuredButtonRect ? L"measured" : L"transform",
           measuredMatchTier,
           correction->layoutOffsetXDip,
           correction->visualScale,
           correction->scaleCenterXDip,
           correction->rasterizationScale,
           correction->measuredButtons.size());
  }
}
static bool TryCorrectShellHookMinRectMessageTai(UINT Msg, WPARAM wParam, LPARAM lParam) {
  if (!g_shellHookMessageTai || Msg != g_shellHookMessageTai ||
      wParam != HSHELL_GETMINRECT || !lParam ||
      g_minimizeAnimationCorrectionUninitializingTai.load(std::memory_order_acquire)) {
    return false;
  }
  SHELLHOOKINFO_TAI shellHookInfo{};
  if (!ReadShellHookInfoTai(lParam, &shellHookInfo)) {
    Wh_Log(L"[MinRectFix] skipped unreadable HSHELL_GETMINRECT payload");
    return true;
  }
  if (!shellHookInfo.hwnd || !IsWindow(shellHookInfo.hwnd)) {
    return true;
  }
  if (WasMinimizeAnimationPayloadAlreadyCorrectedTai(lParam, shellHookInfo)) {
    return true;
  }
  Wh_Log(L"[MinRectFix] HSHELL_GETMINRECT received target=%p raw=(%ld,%ld,%ld,%ld)",
         shellHookInfo.hwnd,
         shellHookInfo.rc.left,
         shellHookInfo.rc.top,
         shellHookInfo.rc.right,
         shellHookInfo.rc.bottom);
  if (!IsRectEmpty(&shellHookInfo.rc)) {
    RECT corrected = shellHookInfo.rc;
    CorrectMinimizeAnimationRectTai(shellHookInfo.hwnd, &corrected);
    if (!EqualRect(&shellHookInfo.rc, &corrected) && WriteShellHookRectTai(lParam, corrected)) {
      SHELLHOOKINFO_TAI remembered = shellHookInfo;
      remembered.rc = corrected;
      RememberMinimizeAnimationCorrectedPayloadTai(lParam, remembered);
    }
    return true;
  }
  RECT decodedPackedRect{};
  if (TryDecodePackedMinimizeRectTai(shellHookInfo, &decodedPackedRect)) {
    RECT before = decodedPackedRect;
    CorrectMinimizeAnimationRectTai(shellHookInfo.hwnd, &decodedPackedRect);
    if (!EqualRect(&before, &decodedPackedRect)) {
      RECT encoded = EncodePackedMinimizeRectTai(decodedPackedRect);
      if (WriteShellHookRectTai(lParam, encoded)) {
        SHELLHOOKINFO_TAI remembered = shellHookInfo;
        remembered.rc = encoded;
        RememberMinimizeAnimationCorrectedPayloadTai(lParam, remembered);
        Wh_Log(L"[MinRectFix] packed decoded before=(%ld,%ld,%ld,%ld) after=(%ld,%ld,%ld,%ld) encoded=(%ld,%ld,%ld,%ld)",
               before.left,
               before.top,
               before.right,
               before.bottom,
               decodedPackedRect.left,
               decodedPackedRect.top,
               decodedPackedRect.right,
               decodedPackedRect.bottom,
               encoded.left,
               encoded.top,
               encoded.right,
               encoded.bottom);
      }
    } else {
      Wh_Log(L"[MinRectFix] packed decoded no-op rect=(%ld,%ld,%ld,%ld)",
             decodedPackedRect.left,
             decodedPackedRect.top,
             decodedPackedRect.right,
             decodedPackedRect.bottom);
    }
    return true;
  }
  Wh_Log(L"[MinRectFix] skipped empty/unrecognized min rect payload");
  return true;
}
static void ClearMinimizeAnimationCorrectionForMonitorTai(const std::wstring& monitorName) {
  if (monitorName.empty()) {
    return;
  }
  std::shared_ptr<const MinimizeAnimationCorrectionTai> removedCorrection;
  {
    std::lock_guard<std::mutex> lock(g_minimizeAnimationCorrectionMutexTai);
    auto it = g_minimizeAnimationCorrectionByMonitorNameTai.find(monitorName);
    if (it != g_minimizeAnimationCorrectionByMonitorNameTai.end()) {
      removedCorrection = std::move(it->second);
      g_minimizeAnimationCorrectionByMonitorNameTai.erase(it);
    }
  }
}
static void SetMinimizeAnimationCorrectionForMonitorTai(
    const std::wstring& monitorName,
    const RECT& monitorRect,
    double layoutOffsetXDip,
    double visualScale,
    double scaleCenterXDip,
    double rasterizationScale,
    const RECT* clampXRect,
    std::vector<MinimizeAnimationMeasuredButtonTai> measuredButtons) {
  if (monitorName.empty() ||
      IsRectEmpty(&monitorRect) ||
      g_minimizeAnimationCorrectionUninitializingTai.load(std::memory_order_acquire)) {
    return;
  }
  if (!std::isfinite(layoutOffsetXDip) ||
      !std::isfinite(visualScale) ||
      !std::isfinite(scaleCenterXDip) ||
      !std::isfinite(rasterizationScale)) {
    return;
  }
  auto correction = std::make_shared<MinimizeAnimationCorrectionTai>();
  correction->layoutOffsetXDip = layoutOffsetXDip;
  correction->visualScale = std::clamp(visualScale, 0.01, 4.0);
  correction->scaleCenterXDip = scaleCenterXDip;
  correction->rasterizationScale = std::clamp(rasterizationScale, 0.25, 8.0);
  correction->monitorRect = monitorRect;
  if (clampXRect && !IsRectEmpty(clampXRect) &&
      clampXRect->right > clampXRect->left) {
    correction->clampXRect = *clampXRect;
    correction->hasClampXRect = true;
  }
  correction->measuredButtons = std::move(measuredButtons);
  std::shared_ptr<const MinimizeAnimationCorrectionTai> previousCorrection;
  {
    std::lock_guard<std::mutex> lock(g_minimizeAnimationCorrectionMutexTai);
    auto it = g_minimizeAnimationCorrectionByMonitorNameTai.find(monitorName);
    if (it != g_minimizeAnimationCorrectionByMonitorNameTai.end() &&
        it->second) {
      previousCorrection = it->second;
    }
    g_minimizeAnimationCorrectionByMonitorNameTai[monitorName] = correction;
  }
  bool shouldLog = true;
  if (previousCorrection) {
    const auto& previous = *previousCorrection;
    shouldLog =
        std::abs(previous.layoutOffsetXDip - correction->layoutOffsetXDip) > 0.01 ||
        std::abs(previous.visualScale - correction->visualScale) > 0.0001 ||
        std::abs(previous.scaleCenterXDip - correction->scaleCenterXDip) > 0.01 ||
        std::abs(previous.rasterizationScale - correction->rasterizationScale) > 0.0001 ||
        previous.hasClampXRect != correction->hasClampXRect ||
        previous.measuredButtons.size() != correction->measuredButtons.size() ||
        !EqualRect(&previous.monitorRect, &correction->monitorRect) ||
        (correction->hasClampXRect &&
         !EqualRect(&previous.clampXRect, &correction->clampXRect));
  }
  if (shouldLog) {
    Wh_Log(L"[MinRectFix] correction monitor=%s offsetDip=%.2f scale=%.4f centerDip=%.2f dpiScale=%.3f clamp=%d [%ld..%ld] measuredButtons=%zu",
           monitorName.c_str(),
           correction->layoutOffsetXDip,
           correction->visualScale,
           correction->scaleCenterXDip,
           correction->rasterizationScale,
           correction->hasClampXRect ? 1 : 0,
           correction->hasClampXRect ? correction->clampXRect.left : 0,
           correction->hasClampXRect ? correction->clampXRect.right : 0,
           correction->measuredButtons.size());
  }
}
static LRESULT WINAPI SendMessageW_HookTai(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
  LRESULT result = SendMessageW_OriginalTai
      ? SendMessageW_OriginalTai(hWnd, Msg, wParam, lParam)
      : 0;
  TryCorrectShellHookMinRectMessageTai(Msg, wParam, lParam);
  return result;
}
static void InitMinimizeAnimationCorrectionTai() {
  g_minimizeAnimationCorrectionUninitializingTai.store(false, std::memory_order_release);
  g_minimizeAnimationCorrectionReadyTai.store(false, std::memory_order_release);
  g_shellHookMessageTai = RegisterWindowMessageW(L"SHELLHOOK");
  HMODULE user32 = GetModuleHandleW(L"user32.dll");
  if (user32) {
    auto sendMessageW = reinterpret_cast<SendMessageW_t>(GetProcAddress(user32, "SendMessageW"));
    if (sendMessageW) {
      if (WindhawkUtils::SetFunctionHook(sendMessageW,
                                         SendMessageW_HookTai,
                                         &SendMessageW_OriginalTai)) {
        Wh_Log(L"[MinRectFix] Successfully hooked SendMessageW");
      } else {
        Wh_Log(L"[MinRectFix] Failed to hook SendMessageW");
      }
    }
  }
  g_minimizeAnimationCorrectionReadyTai.store(g_shellHookMessageTai != 0, std::memory_order_release);
  Wh_Log(L"[MinRectFix] initialized without persistent window subclassing");
}
static void UninitMinimizeAnimationCorrectionTai() {
  g_minimizeAnimationCorrectionUninitializingTai.store(true, std::memory_order_release);
  g_minimizeAnimationCorrectionReadyTai.store(false, std::memory_order_release);
  decltype(g_minimizeAnimationCorrectionByMonitorNameTai) correctionsToDestroy;
  {
    std::lock_guard<std::mutex> lock(g_minimizeAnimationCorrectionMutexTai);
    correctionsToDestroy.swap(
        g_minimizeAnimationCorrectionByMonitorNameTai);
  }
  g_shellHookMessageTai = 0;
}
std::wstring EscapeXmlAttribute(std::wstring_view data) {
  std::wstring buffer;
  buffer.reserve(data.size());
  for (wchar_t c : data) buffer.append((c == L'&') ? L"&amp;" : (c == L'\"') ? L"&quot;" : (c == L'<') ? L"&lt;" : (c == L'>') ? L"&gt;" : std::wstring(1, c));
  return buffer;
}
Style GetStyleFromXamlSetters(const std::wstring_view type, const std::wstring_view xamlStyleSetters, std::wstring& outXaml) {
  std::wstring xaml =
      LR"(<ResourceDictionary
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
    xmlns:d="http://schemas.microsoft.com/expression/blend/2008"
    xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006"
    xmlns:muxc="using:Microsoft.UI.Xaml.Controls")";
  if (auto pos = type.rfind('.'); pos != type.npos) {
    auto typeNamespace = std::wstring_view(type).substr(0, pos);
    auto typeName = std::wstring_view(type).substr(pos + 1);
    xaml += L"\n    xmlns:windhawkstyler=\"using:";
    xaml += EscapeXmlAttribute(typeNamespace);
    xaml += L"\">\n    <Style TargetType=\"windhawkstyler:";
    xaml += EscapeXmlAttribute(typeName);
    xaml += L"\">\n";
  } else {
    xaml += L">\n    <Style TargetType=\"";
    xaml += EscapeXmlAttribute(type);
    xaml += L"\">\n";
  }
  xaml += xamlStyleSetters;
  xaml +=
      L"    </Style>\n"
      L"</ResourceDictionary>";
  outXaml = xaml;
  auto resourceDictionary = Markup::XamlReader::Load(xaml).as<ResourceDictionary>();
  auto [styleKey, styleInspectable] = resourceDictionary.First().Current();
  return styleInspectable.as<Style>();
}
void SetElementPropertyFromString(FrameworkElement obj, const std::wstring& type, const std::wstring& propertyName, const std::wstring& propertyValue, bool isXamlValue) {
  if(!obj) return;
  std::wstring outXamlResult;
  try {
    std::wstring xamlSetter = L"<Setter Property=\"";
    xamlSetter += EscapeXmlAttribute(propertyName);
    xamlSetter += L"\"";
    if (isXamlValue) {
      xamlSetter +=
          L">\n"
          L"    <Setter.Value>\n";
      xamlSetter += propertyValue;
      xamlSetter += L"\n    </Setter.Value>\n";
      xamlSetter += L"</Setter>";
    } else {
      xamlSetter += L" Value=\"";
      xamlSetter += EscapeXmlAttribute(propertyValue);
      xamlSetter += L"\"/>";
    }
    auto style = GetStyleFromXamlSetters(type, xamlSetter, outXamlResult);
    for (uint32_t i = 0; i < style.Setters().Size(); ++i) {
      auto setter = style.Setters().GetAt(i).as<Setter>();
      obj.SetValue(setter.Property(), setter.Value());
    }
  } catch (const std::exception& ex) {
    if (!outXamlResult.empty()) {
      Wh_Log(L"Error: %S. Xaml Result: %s", ex.what(), outXamlResult.c_str());
    } else {
      Wh_Log(L"Error: %S", ex.what());
    }
  } catch (const winrt::hresult_error& ex) {
    if (!outXamlResult.empty()) {
      Wh_Log(L"Error %08X: %s. Xaml Result: %s", ex.code(), ex.message().c_str(), outXamlResult.c_str());
    } else {
      Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
  } catch (...) {
    if (!outXamlResult.empty()) {
      Wh_Log(L"Unknown error occurred while setting property. Xaml Result: %s", outXamlResult.c_str());
    } else {
      Wh_Log(L"Unknown error occurred while setting property.");
    }
  }
}
void SetElementPropertyFromString(FrameworkElement obj, const std::wstring& type, const std::wstring& propertyName, const std::wstring& propertyValue) { return SetElementPropertyFromString(obj, type, propertyName, propertyValue, false); }
std::vector<std::wstring> SplitAndTrim(PCWSTR input) {
  std::vector<std::wstring> result;
  if (!input || *input == L'\0') {
    return result;
  }
  std::wstringstream ss(input);
  std::wstring item;
  while (std::getline(ss, item, L';')) {
    size_t start = item.find_first_not_of(L" \t");
    size_t end = item.find_last_not_of(L" \t");
    if (start != std::wstring::npos && end != std::wstring::npos) {
      std::wstring trimmed = item.substr(start, end - start + 1);
      if (!trimmed.empty()) {
        result.push_back(trimmed);
      }
    }
  }
  return result;
}
void CompileDividedAppPatternsTai(
    std::vector<std::wstring> const& patterns) {
  g_settings.compiledDividedAppPatterns.clear();
  g_settings.compiledDividedAppPatterns.reserve(patterns.size());
  for (const auto& pattern : patterns) {
    try {
      g_settings.compiledDividedAppPatterns.emplace_back(
          pattern,
          std::regex_constants::icase |
              std::regex_constants::optimize);
    } catch (const std::regex_error&) {
      Wh_Log(L"Invalid DividedAppNames regex ignored: %s", pattern.c_str());
    }
  }
}
bool MatchesDividedAppPatternTai(
    std::wstring const& value,
    std::wregex const& pattern) {
  try {
    return std::regex_search(value, pattern);
  } catch (const std::regex_error&) {
    return false;
  }
}
std::atomic<bool> g_scheduled_low_priority_update = false;
std::atomic<bool> g_delayed_apply_worker_running = false;
std::atomic<int64_t> g_delayed_apply_due_ms = 0;
std::atomic<unsigned long long> g_delayed_apply_generation = 0;
std::atomic<bool> g_initial_style_apply_completed = false;
std::atomic<bool> g_initial_taskbar_size_apply_done = false;
std::atomic<int64_t> g_initial_style_apply_not_before_ms = 0;
std::atomic<int> g_force_style_apply_passes = 0;
std::atomic<int> g_high_priority_dispatch_passes = 0;
std::atomic<int> g_reset_animation_target_passes = 0;
std::atomic<int64_t> g_last_geometry_critical_apply_ms = 0;
std::atomic<bool> g_animation_followup_worker_running = false;
std::atomic<int64_t> g_suppress_low_priority_apply_until_ms = 0;
std::atomic<bool> g_worker_threads_stopping = false;
// Fork addition: Win32 threads rather than std::thread, like
// g_notificationCenterHookWaitThread. A std::thread still joinable when this
// DLL's globals are destroyed at process exit calls std::terminate, and
// Explorer's short-lived helper processes exited that way, logged as
// libc++.whl 0x40000015 crashes.
std::mutex g_delayed_apply_worker_thread_mutex;
HANDLE g_delayed_apply_worker_thread = nullptr;
std::mutex g_delayed_apply_worker_wait_mutex;
std::condition_variable g_delayed_apply_worker_wake;
std::mutex g_animation_followup_worker_thread_mutex;
HANDLE g_animation_followup_worker_thread = nullptr;
constexpr int kDefaultStyleDebounceDelayMs = 150;
constexpr int kTaskbarIslandAnimationDurationMs = 250;
// Fork addition: see TaskbarClipHoldTai. The glide starts a frame or two after
// the pass that asks for it.
constexpr int kTaskbarClipHoldMs = kTaskbarIslandAnimationDurationMs + 50;
constexpr int kStartButtonAnchorStablePassesRequired = 2;
constexpr double kTaskbarVirtualSurfaceMaxPhysicalWidth =
    static_cast<double>(std::numeric_limits<SHORT>::max()) / 2.0;
constexpr int kLowPriorityStyleDelayMs =
    kDefaultStyleDebounceDelayMs + (kTaskbarIslandAnimationDurationMs * 3);
constexpr int kExplorerStartupSettleAnimationWindows = 6;
constexpr int kInitialExplorerStyleDelayMs =
    kLowPriorityStyleDelayMs + kDefaultStyleDebounceDelayMs +
    (kTaskbarIslandAnimationDurationMs * kExplorerStartupSettleAnimationWindows);
constexpr int kGeometryCriticalApplyMinIntervalMs = kDefaultStyleDebounceDelayMs / 2;
constexpr int kInitialExplorerStyleRetryDelayMs = kTaskbarIslandAnimationDurationMs * 2;
constexpr int kButtonSizeLowPrioritySuppressionMs = kTaskbarIslandAnimationDurationMs;
constexpr int kGeometryCriticalLowPrioritySuppressionMs =
    (kTaskbarIslandAnimationDurationMs * 2) + kDefaultStyleDebounceDelayMs;
constexpr int kScheduledLowPriorityFlagTtlMs =
    kLowPriorityStyleDelayMs + kDefaultStyleDebounceDelayMs + kTaskbarIslandAnimationDurationMs;
constexpr double kMinimumTrustedRefreshHz = 24.0;
constexpr double kMaximumTrustedRefreshHz = 1000.0;
constexpr int kDefaultFrameIntervalMs = 16;
constexpr int kMinimumFrameIntervalMs = 1;
constexpr int kMaximumFrameIntervalMs = 42;
constexpr int kAnimationFollowupGraceFrames = 2;
constexpr float kDisplayGeometryChangeToleranceDip = 0.5f;
constexpr float kDisplayRasterizationChangeTolerance = 0.001f;
template <typename TAnimation>
void ConfigureTaskbarIslandAnimation(TAnimation const& animation) {
  animation.Duration(winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(kTaskbarIslandAnimationDurationMs)));
  animation.DelayTime(winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(0)));
}
winrt::Windows::UI::Composition::CompositionEasingFunction CreateTaskbarIslandEasingFunction(
    winrt::Windows::UI::Composition::Compositor const& compositor) {
  if (!compositor) {
    return nullptr;
  }
  // Keep every moving piece on the same curve. The explicit ease-out avoids
  // one visual catching up linearly while another decelerates, which reads as
  // rubber-banding when the taskbar island is resized, translated, and scaled
  // at the same time.
  return compositor.CreateCubicBezierEasingFunction(
      winrt::Windows::Foundation::Numerics::float2{0.16f, 1.0f},
      winrt::Windows::Foundation::Numerics::float2{0.30f, 1.0f});
}
template <typename TAnimation, typename TValue>
void InsertTaskbarIslandKeyFrame(TAnimation const& animation,
                                 float progress,
                                 TValue const& value) {
  if (auto compositor = animation.Compositor()) {
    if (auto easing = CreateTaskbarIslandEasingFunction(compositor)) {
      animation.InsertKeyFrame(progress, value, easing);
      return;
    }
  }
  animation.InsertKeyFrame(progress, value);
}
float ApplyTaskbarIslandEasingForEstimate(float progress) {
  progress = std::clamp(progress, 0.0f, 1.0f);
  // Approximation of the compositor ease-out used above. This is only for
  // calculating a safe start value when an in-flight background shape animation
  // is retargeted; all real animations use the compositor easing function.
  const float inv = 1.0f - progress;
  return 1.0f - (inv * inv * inv);
}
float LerpFloat(float from, float to, float progress) {
  return from + ((to - from) * progress);
}
float EstimateAnimationValue(float from, float to, int64_t startedMs, int64_t nowMs) {
  if (startedMs <= 0 || nowMs <= startedMs) {
    return from;
  }
  float progress = static_cast<float>(nowMs - startedMs) / static_cast<float>(kTaskbarIslandAnimationDurationMs);
  if (progress <= 0.0f) {
    return from;
  }
  if (progress >= 1.0f) {
    return to;
  }
   return LerpFloat(from, to, ApplyTaskbarIslandEasingForEstimate(progress));
}
static float SnapToPhysicalPixel(float value, float rasterizationScale);
float SnapScaleForPhysicalPixels(float scale,
                                 float unscaledWidth,
                                 float rasterizationScale) {
  if (unscaledWidth <= 0.0f || !std::isfinite(unscaledWidth) ||
      !std::isfinite(scale)) {
    return 1.0f;
  }
  const float snappedWidth =
      SnapToPhysicalPixel(unscaledWidth * scale, rasterizationScale);
  if (snappedWidth <= 0.0f || !std::isfinite(snappedWidth)) {
    return scale;
  }
  return snappedWidth / unscaledWidth;
}
float CalculateTaskbarIslandScale(float screenLeft,
                                  float screenRight,
                                  float screenWidth,
                                  float scaleCenterX,
                                  float rasterizationScale) {
  if (screenWidth <= 0.0f || screenRight <= screenLeft ||
      !std::isfinite(screenLeft) || !std::isfinite(screenRight) ||
      !std::isfinite(screenWidth) || !std::isfinite(scaleCenterX)) {
    return 1.0f;
  }
  const float unscaledWidth = screenRight - screenLeft;
  float targetScale = 1.0f;
  // Scale only as much as needed to keep the island inside the current screen.
  // This is intentionally not limited by a user setting: once the task area is
  // wider than the monitor, shrinking to any size is safer than allowing
  // Explorer's native overflow layout to appear and destabilize the taskbar.
  if (screenLeft < 0.0f && scaleCenterX > screenLeft) {
    targetScale = std::min(targetScale,
                           scaleCenterX / (scaleCenterX - screenLeft));
  }
  if (screenRight > screenWidth && screenRight > scaleCenterX) {
    targetScale = std::min(targetScale,
                           (screenWidth - scaleCenterX) /
                               (screenRight - scaleCenterX));
  }
  if (!std::isfinite(targetScale) || targetScale <= 0.0f) {
    targetScale = screenWidth / unscaledWidth;
  }
  if (!std::isfinite(targetScale) || targetScale <= 0.0f) {
    return 1.0f;
  }
  targetScale = std::min(targetScale, 1.0f);
  const float snappedScale = SnapScaleForPhysicalPixels(targetScale,
                                                        unscaledWidth,
                                                        rasterizationScale);
  if (std::isfinite(snappedScale) && snappedScale > 0.0f) {
    // Pixel snapping can round the scaled width up by a fraction of a pixel.
    // Never let snapping pick a larger scale than the geometric fit.
    targetScale = std::min(targetScale, snappedScale);
  }
  return std::min(targetScale, 1.0f);
}
float ApplyScaleToScreenX(float screenX, float scaleCenterX, float scale) {
  return scaleCenterX + ((screenX - scaleCenterX) * scale);
}
void SetVisualScaleCenterAndAnimate(
    winrt::Windows::UI::Composition::Visual const& visual,
    float targetScale,
    float localCenterX,
    float localCenterY,
    float visualOffsetTolerance,
    bool animate) {
  if (!visual) {
    return;
  }
  if (!std::isfinite(targetScale) || targetScale <= 0.0f) {
    targetScale = 1.0f;
  }
  if (!std::isfinite(localCenterX)) {
    localCenterX = 0.0f;
  }
  if (!std::isfinite(localCenterY)) {
    localCenterY = 0.0f;
  }
  visual.CenterPoint({localCenterX, localCenterY, visual.CenterPoint().z});
  const auto currentScale = visual.Scale();
  if (std::abs(currentScale.x - targetScale) <= visualOffsetTolerance &&
      std::abs(currentScale.y - targetScale) <= visualOffsetTolerance) {
    return;
  }
  if (animate) {
    if (auto compositor = visual.Compositor()) {
      auto scaleAnimation = compositor.CreateVector3KeyFrameAnimation();
      ConfigureTaskbarIslandAnimation(scaleAnimation);
      InsertTaskbarIslandKeyFrame(
          scaleAnimation,
          1.0f,
          winrt::Windows::Foundation::Numerics::float3{
              targetScale, targetScale, currentScale.z});
      visual.StartAnimation(L"Scale", scaleAnimation);
      return;
    }
  }
  visual.StopAnimation(L"Scale");
  visual.Scale({targetScale, targetScale, currentScale.z});
}
void ResetBackgroundVisualTargetCache(TaskbarState& state) {
  state.lastBackgroundShapeTargetWidth = 0.0f;
  state.lastBackgroundShapeTargetHeight = 0.0f;
  state.lastBackgroundShapeTargetOffsetX = 0.0f;
  state.lastBackgroundShapeTargetOffsetY = 0.0f;
  state.backgroundAnimationFromWidth = 0.0f;
  state.backgroundAnimationToWidth = 0.0f;
  state.backgroundAnimationFromOffsetX = 0.0f;
  state.backgroundAnimationToOffsetX = 0.0f;
  state.backgroundAnimationFromOffsetY = 0.0f;
  state.backgroundAnimationToOffsetY = 0.0f;
  state.backgroundAnimationStartMs = 0;
}
void ResetBackgroundVisualCache(TaskbarState& state) {
  ResetBackgroundVisualTargetCache(state);
  state.backgroundFillIdentity = 0;
  state.lastBackgroundStyleGeneration = 0;
}
struct TaskbarBackgroundCompositionResourcesTai {
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry clipGeometry{nullptr};
  winrt::Windows::UI::Composition::CompositionGeometricClip clip{nullptr};
  winrt::Windows::UI::Composition::ShapeVisual borderVisual{nullptr};
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry borderGeometry{nullptr};
  winrt::Windows::UI::Composition::CompositionSpriteShape borderShape{nullptr};
  winrt::Windows::UI::Composition::CompositionColorBrush borderBrush{nullptr};
};
bool TryGetTaskbarBackgroundCompositionResourcesTai(
    FrameworkElement const& backgroundFillChild,
    winrt::Windows::UI::Composition::Visual const& backgroundFillVisual,
    TaskbarBackgroundCompositionResourcesTai* resources) {
  if (!backgroundFillChild || !backgroundFillVisual || !resources) {
    return false;
  }
  try {
    auto clip = backgroundFillVisual.Clip().try_as<
        winrt::Windows::UI::Composition::CompositionGeometricClip>();
    auto clipGeometry = clip
        ? clip.Geometry().try_as<
              winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry>()
        : nullptr;
    auto borderVisual =
        winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
            GetElementChildVisual(backgroundFillChild)
                .try_as<winrt::Windows::UI::Composition::ShapeVisual>();
    if (!clipGeometry || !borderVisual || borderVisual.Shapes().Size() != 1) {
      return false;
    }
    auto borderShape = borderVisual.Shapes()
        .GetAt(0)
        .try_as<winrt::Windows::UI::Composition::CompositionSpriteShape>();
    auto borderGeometry = borderShape
        ? borderShape.Geometry().try_as<
              winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry>()
        : nullptr;
    auto borderBrush = borderShape
        ? borderShape.StrokeBrush().try_as<
              winrt::Windows::UI::Composition::CompositionColorBrush>()
        : nullptr;
    if (!borderShape || !borderGeometry || !borderBrush) {
      return false;
    }
    resources->clipGeometry = clipGeometry;
    resources->clip = clip;
    resources->borderVisual = borderVisual;
    resources->borderGeometry = borderGeometry;
    resources->borderShape = borderShape;
    resources->borderBrush = borderBrush;
    return true;
  } catch (...) {
    return false;
  }
}
bool CreateTaskbarBackgroundCompositionResourcesTai(
    FrameworkElement const& backgroundFillChild,
    winrt::Windows::UI::Composition::Visual const& backgroundFillVisual,
    winrt::Windows::UI::Composition::Compositor const& compositor,
    TaskbarBackgroundCompositionResourcesTai* resources) {
  if (!backgroundFillChild || !backgroundFillVisual || !compositor ||
      !resources) {
    return false;
  }
  try {
    resources->clipGeometry = compositor.CreateRoundedRectangleGeometry();
    resources->clip = compositor.CreateGeometricClip(resources->clipGeometry);
    resources->borderVisual = compositor.CreateShapeVisual();
    resources->borderGeometry = compositor.CreateRoundedRectangleGeometry();
    resources->borderShape =
        compositor.CreateSpriteShape(resources->borderGeometry);
    resources->borderBrush = compositor.CreateColorBrush();
    resources->borderShape.StrokeBrush(resources->borderBrush);
    resources->borderShape.FillBrush(nullptr);
    resources->borderVisual.Shapes().Append(resources->borderShape);
    backgroundFillVisual.Clip(resources->clip);
    winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
        SetElementChildVisual(backgroundFillChild, resources->borderVisual);
    return true;
  } catch (...) {
    *resources = {};
    return false;
  }
}
void ResetAnimationTargetCache(TaskbarState& state) {
  state.hasLastTargetTaskFrameOffsetX = false;
  state.hasLastTargetTaskbarIslandScale = false;
  state.lastTargetTaskbarIslandScale = 1.0f;
  state.lastTaskbarIslandScaleCenterX = 0.0f;
  state.hasLastTargetTrayOffsetX = false;
  state.hasLastTargetWidgetOffset = false;
  state.hasLastStartButtonAnchorRect = false;
  state.hasStableStartButtonAnchorRect = false;
  state.startButtonAnchorStablePasses = 0;
  ResetBackgroundVisualTargetCache(state);
}
bool CheckAndUpdateDisplayGeometrySignature(TaskbarState& state,
                                            FrameworkElement const& xamlRootContent,
                                            FrameworkElement const& taskFrame,
                                            float rasterizationScale) {
  const float rootWidth = static_cast<float>(xamlRootContent.ActualWidth());
  const float rootHeight = static_cast<float>(xamlRootContent.ActualHeight());
  const float taskFrameWidth = taskFrame ? static_cast<float>(taskFrame.ActualWidth()) : 0.0f;
  const float taskFrameHeight = taskFrame ? static_cast<float>(taskFrame.ActualHeight()) : 0.0f;
  const bool validSignature =
      std::isfinite(rootWidth) && rootWidth > 0.0f &&
      std::isfinite(rootHeight) && rootHeight > 0.0f &&
      std::isfinite(rasterizationScale) && rasterizationScale > 0.0f;
  if (!validSignature) {
    return false;
  }
  const bool changed =
      !state.hasLastDisplayGeometrySignature ||
      std::abs(state.lastObservedRootWidth - rootWidth) > kDisplayGeometryChangeToleranceDip ||
      std::abs(state.lastObservedRootHeight - rootHeight) > kDisplayGeometryChangeToleranceDip ||
      std::abs(state.lastObservedRasterizationScale - rasterizationScale) > kDisplayRasterizationChangeTolerance ||
      std::abs(state.lastObservedTaskFrameWidth - taskFrameWidth) > kDisplayGeometryChangeToleranceDip ||
      std::abs(state.lastObservedTaskFrameHeight - taskFrameHeight) > kDisplayGeometryChangeToleranceDip;
  state.lastObservedRootWidth = rootWidth;
  state.lastObservedRootHeight = rootHeight;
  state.lastObservedRasterizationScale = rasterizationScale;
  state.lastObservedTaskFrameWidth = taskFrameWidth;
  state.lastObservedTaskFrameHeight = taskFrameHeight;
  state.hasLastDisplayGeometrySignature = true;
  return changed;
}
void ApplySettings(HWND hTaskbarWnd);
int64_t DelayedApplyNowMs() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}
int GetCompositionFrameIntervalMs(HWND hwnd) {
  DWM_TIMING_INFO timing{};
  timing.cbSize = sizeof(timing);
  if (SUCCEEDED(DwmGetCompositionTimingInfo(hwnd, &timing)) &&
      timing.rateRefresh.uiNumerator > 0 &&
      timing.rateRefresh.uiDenominator > 0) {
    const double detectedRefreshHz =
        static_cast<double>(timing.rateRefresh.uiNumerator) /
        static_cast<double>(timing.rateRefresh.uiDenominator);
    const double clampedRefreshHz = std::clamp(detectedRefreshHz,
                                               kMinimumTrustedRefreshHz,
                                               kMaximumTrustedRefreshHz);
    return ClampInt(static_cast<int>((1000.0 / clampedRefreshHz) + 0.5),
                    kMinimumFrameIntervalMs,
                    kMaximumFrameIntervalMs);
  }
  return kDefaultFrameIntervalMs;
}
int GetTaskbarIslandFollowupPassCount(HWND hwnd) {
  const int frameIntervalMs = GetCompositionFrameIntervalMs(hwnd);
  const int followupWindowMs =
      kTaskbarIslandAnimationDurationMs +
      (frameIntervalMs * kAnimationFollowupGraceFrames);
  return std::max(1, (followupWindowMs + frameIntervalMs - 1) / frameIntervalMs);
}
void ArmStyleApplyPasses(int passCount, bool resetAnimationTargets = false) {
  passCount = std::max(1, passCount);
  g_force_style_apply_passes.store(passCount);
  g_high_priority_dispatch_passes.store(passCount);
  if (resetAnimationTargets) {
    g_reset_animation_target_passes.store(passCount);
  }
}
void ArmStyleFollowupPasses(HWND hwnd, bool resetAnimationTargets = false) {
  ArmStyleApplyPasses(GetTaskbarIslandFollowupPassCount(hwnd), resetAnimationTargets);
}
void ArmSingleStyleApplyPass(bool resetAnimationTargets = false) {
  ArmStyleApplyPasses(1, resetAnimationTargets);
}
bool WaitForConditionWithTimeout(std::function<bool()> condition,
                                 int timeoutMs,
                                 int pollIntervalMs) {
  const int64_t startMs = DelayedApplyNowMs();
  while (!condition()) {
    if (g_unloading && timeoutMs > 0) {
      // During unload we still wait briefly for workers/hooks to exit, but never
      // spin forever inside code that may be unloaded by recompilation.
    }
    const int64_t elapsedMs = DelayedApplyNowMs() - startMs;
    if (elapsedMs >= timeoutMs) {
      return false;
    }
    Sleep(static_cast<DWORD>(std::max(1, pollIntervalMs)));
  }
  return true;
}
// Fork addition: waits for a worker thread to finish and closes its handle.
void JoinWorkerThreadTai(HANDLE& thread) {
  if (thread) {
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    thread = nullptr;
  }
}
// Fork addition: wakes DelayedApplyWorker once its due time or the stop flag
// has changed. The worker checks both while holding
// g_delayed_apply_worker_wait_mutex, then waits. Taking the mutex first means
// the worker has either not checked yet or is already waiting, so the wake-up
// can't slip in between and be lost, leaving it asleep.
void WakeDelayedApplyWorkerTai() {
  { std::lock_guard<std::mutex> lock(g_delayed_apply_worker_wait_mutex); }
  g_delayed_apply_worker_wake.notify_all();
}
void QueueTaskbarAnimationFollowup(HWND hTaskbarWnd) {
  if (g_unloading || g_worker_threads_stopping.load() ||
      !hTaskbarWnd || !IsWindow(hTaskbarWnd)) {
    return;
  }
  bool expected = false;
  if (!g_animation_followup_worker_running.compare_exchange_strong(expected, true)) {
    return;
  }
  std::lock_guard<std::mutex> lock(g_animation_followup_worker_thread_mutex);
  if (g_unloading || g_worker_threads_stopping.load()) {
    g_animation_followup_worker_running = false;
    return;
  }
  JoinWorkerThreadTai(g_animation_followup_worker_thread);
  g_animation_followup_worker_thread = CreateThread(
    nullptr, 0, [](LPVOID parameter) -> DWORD {
      HWND hTaskbarWnd = static_cast<HWND>(parameter);
      struct FollowupWorkerGuard {
        ~FollowupWorkerGuard() { g_animation_followup_worker_running = false; }
      } followupWorkerGuard;
      try {
        const int frameIntervalMs = GetCompositionFrameIntervalMs(hTaskbarWnd);
        const int followupWindowMs =
            kTaskbarIslandAnimationDurationMs +
            (frameIntervalMs * kAnimationFollowupGraceFrames);
        int elapsedMs = 0;
        while (elapsedMs < followupWindowMs) {
          Sleep(static_cast<DWORD>(frameIntervalMs));
          elapsedMs += frameIntervalMs;
          if (g_unloading || g_worker_threads_stopping.load() ||
              !hTaskbarWnd || !IsWindow(hTaskbarWnd)) {
            break;
          }
          ArmSingleStyleApplyPass();
          ApplySettings(hTaskbarWnd);
        }
      } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Animation follow-up worker failed %08X: %s", ex.code(), ex.message().c_str());
      } catch (...) {
        Wh_Log(L"Animation follow-up worker failed: %08X", winrt::to_hresult());
      }
      return 0;
    }, hTaskbarWnd, 0, nullptr);
  if (!g_animation_followup_worker_thread) {
    g_animation_followup_worker_running = false;
    Wh_Log(L"Failed to create animation follow-up worker: %lu", GetLastError());
  }
}
void DelayedApplyWorker();
void EnsureDelayedApplyWorker() {
  if (g_unloading || g_worker_threads_stopping.load()) {
    return;
  }
  bool expected = false;
  if (g_delayed_apply_worker_running.compare_exchange_strong(expected, true)) {
    std::lock_guard<std::mutex> lock(g_delayed_apply_worker_thread_mutex);
    if (g_unloading || g_worker_threads_stopping.load()) {
      g_delayed_apply_worker_running = false;
      return;
    }
    JoinWorkerThreadTai(g_delayed_apply_worker_thread);
    g_delayed_apply_worker_thread = CreateThread(
        nullptr, 0,
        [](LPVOID) -> DWORD {
          DelayedApplyWorker();
          return 0;
        },
        nullptr, 0, nullptr);
    if (!g_delayed_apply_worker_thread) {
      g_delayed_apply_worker_running = false;
      Wh_Log(L"Failed to create delayed apply worker: %lu", GetLastError());
      return;
    }
  }
  WakeDelayedApplyWorkerTai();
}
void RequestTaskbarButtonSizeRelayout() {
  if (g_unloading) {
    return;
  }
  // Taskbar buttons are virtualized/recycled. Instead of forcing an arbitrary
  // number of relayout passes, mark button widths as customized and kick one
  // immediate style pass. Every realized/recycled button is validated in the
  // normal taskbar child loop and fixed only if its width is wrong.
  g_taskbarButtonWidthCustomized = true;
  ArmSingleStyleApplyPass(true);
  g_scheduled_low_priority_update = false;
  g_suppress_low_priority_apply_until_ms =
      DelayedApplyNowMs() + kButtonSizeLowPrioritySuppressionMs;
  HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
  if (hTaskbarWnd && IsWindow(hTaskbarWnd)) {
    ApplySettings(hTaskbarWnd);
  }
}
void ArmInitialExplorerStyleApplyDelay() {
  g_initial_style_apply_completed = false;
  g_initial_taskbar_size_apply_done = false;
  g_initial_style_apply_not_before_ms =
      DelayedApplyNowMs() + kInitialExplorerStyleDelayMs;
  Wh_Log(L"Initial Explorer style apply armed");
}
bool InitializeDebounce() {
  // Kept as a compatibility shim for older call sites. The old DispatcherTimer
  // debounce was removed because timer creation/stop could race Explorer/XAML
  // initialization and crash. Scheduling is now handled by DelayedApplyWorker.
  g_worker_threads_stopping = false;
  g_already_requested_debounce_initializing = false;
  return true;
}
void CleanupDebounce() {
  g_worker_threads_stopping = true;
  g_already_requested_debounce_initializing = false;
  g_scheduled_low_priority_update = false;
  g_delayed_apply_due_ms = 0;
  g_delayed_apply_generation.fetch_add(1);
  WakeDelayedApplyWorkerTai();
  HANDLE animationFollowupWorker;
  {
    std::lock_guard<std::mutex> lock(g_animation_followup_worker_thread_mutex);
    animationFollowupWorker =
        std::exchange(g_animation_followup_worker_thread, nullptr);
  }
  HANDLE delayedApplyWorker;
  {
    std::lock_guard<std::mutex> lock(g_delayed_apply_worker_thread_mutex);
    delayedApplyWorker = std::exchange(g_delayed_apply_worker_thread, nullptr);
  }
  JoinWorkerThreadTai(animationFollowupWorker);
  JoinWorkerThreadTai(delayedApplyWorker);
  g_animation_followup_worker_running = false;
  g_delayed_apply_worker_running = false;
}
void DelayedApplyWorker() {
  struct DelayedWorkerGuard {
    ~DelayedWorkerGuard() {
      g_delayed_apply_worker_running = false;
    }
  } delayedWorkerGuard;
  std::unique_lock<std::mutex> waitLock(g_delayed_apply_worker_wait_mutex);
  try {
    for (;;) {
      if (g_unloading || g_worker_threads_stopping.load()) {
        break;
      }
      int64_t dueMs = g_delayed_apply_due_ms.load();
      if (dueMs <= 0) {
        g_delayed_apply_worker_wake.wait(waitLock, [] {
          return g_unloading || g_worker_threads_stopping.load() ||
                 g_delayed_apply_due_ms.load() > 0;
        });
        continue;
      }
      int64_t nowMs = DelayedApplyNowMs();
      if (nowMs < dueMs) {
        g_delayed_apply_worker_wake.wait_for(
            waitLock,
            std::chrono::milliseconds(std::max<int64_t>(1, dueMs - nowMs)),
            [dueMs] {
              return g_unloading || g_worker_threads_stopping.load() ||
                     g_delayed_apply_due_ms.load() != dueMs;
            });
        continue;
      }
      unsigned long long generation = g_delayed_apply_generation.load();
      waitLock.unlock();
      HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
      if (!hTaskbarWnd || !IsWindow(hTaskbarWnd)) {
        Wh_Log(L"Delayed apply postponed: taskbar window is not ready");
        g_delayed_apply_generation.fetch_add(1);
        g_delayed_apply_due_ms = DelayedApplyNowMs() + kInitialExplorerStyleRetryDelayMs;
        waitLock.lock();
        continue;
      }
      g_scheduled_low_priority_update = false;
      Wh_Log(L"Delayed apply triggered");
      const bool initialStyleApply = !g_initial_style_apply_completed.load();
      if (initialStyleApply) {
        ArmStyleFollowupPasses(hTaskbarWnd, true);
      }
      if (!g_initial_style_apply_completed.load() &&
          !g_initial_taskbar_size_apply_done.exchange(true)) {
        ApplySettingsTBIconSize(g_settings_tbiconsize.taskbarHeight);
      }
      ApplySettings(hTaskbarWnd);
      if (!g_initial_style_apply_completed.load() && !g_unloading) {
        Wh_Log(L"Initial ApplyStyle did not complete; retrying delayed apply");
        g_delayed_apply_generation.fetch_add(1);
        g_delayed_apply_due_ms = DelayedApplyNowMs() + kInitialExplorerStyleRetryDelayMs;
        waitLock.lock();
        continue;
      }
      if (g_delayed_apply_generation.load() == generation) {
        int64_t expectedDueMs = dueMs;
        g_delayed_apply_due_ms.compare_exchange_strong(expectedDueMs, 0);
      }
      waitLock.lock();
    }
  } catch (winrt::hresult_error const& ex) {
    Wh_Log(L"Delayed apply worker failed %08X: %s", ex.code(), ex.message().c_str());
  } catch (...) {
    Wh_Log(L"Delayed apply worker failed: %08X", winrt::to_hresult());
  }
}
void ApplySettingsDebounced(int delayMs) {
  if (g_unloading) {
    return;
  }
  if (delayMs <= 0) {
    delayMs = kLowPriorityStyleDelayMs;
  }
  if (delayMs < 1) {
    delayMs = kDefaultStyleDebounceDelayMs;
  }
  int64_t nowMs = DelayedApplyNowMs();
  int64_t dueMs = nowMs + delayMs;
  int64_t initialNotBeforeMs = g_initial_style_apply_not_before_ms.load();
  if (!g_initial_style_apply_completed.load() && initialNotBeforeMs > dueMs) {
    dueMs = initialNotBeforeMs;
  }
  g_delayed_apply_generation.fetch_add(1);
  g_delayed_apply_due_ms = dueMs;
  Wh_Log(L"Scheduled delayed apply in %lld ms", static_cast<long long>(std::max<int64_t>(0, dueMs - nowMs)));
  EnsureDelayedApplyWorker();
}
void ApplySettingsDebounced() {
  ApplySettingsDebounced(kDefaultStyleDebounceDelayMs);
}
void ApplySettingsFromTaskbarThreadImmediately() {
  if (g_unloading) {
    return;
  }
  int64_t initialNotBeforeMs = g_initial_style_apply_not_before_ms.load();
  if (!g_initial_style_apply_completed.load() && initialNotBeforeMs > DelayedApplyNowMs()) {
    ApplySettingsDebounced(1);
    return;
  }
  g_scheduled_low_priority_update = false;
  g_delayed_apply_due_ms = 0;
  g_delayed_apply_generation.fetch_add(1);
  HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
  ArmStyleFollowupPasses(hTaskbarWnd);
  g_suppress_low_priority_apply_until_ms =
      DelayedApplyNowMs() + kGeometryCriticalLowPrioritySuppressionMs;
  if (!hTaskbarWnd || !IsWindow(hTaskbarWnd)) {
    Wh_Log(L"Immediate apply skipped: taskbar window is not ready");
    return;
  }
  Wh_Log(L"Immediate taskbar animation apply");
  ApplySettings(hTaskbarWnd);
  QueueTaskbarAnimationFollowup(hTaskbarWnd);
}
void ApplySettingsFromTaskbarThreadGeometryChanged() {
  if (g_unloading) {
    return;
  }
  int64_t nowMs = DelayedApplyNowMs();
  int64_t initialNotBeforeMs = g_initial_style_apply_not_before_ms.load();
  if (!g_initial_style_apply_completed.load() && initialNotBeforeMs > nowMs) {
    ApplySettingsDebounced(1);
    return;
  }
  HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
  int64_t lastMs = g_last_geometry_critical_apply_ms.load();
  while (nowMs - lastMs >= kGeometryCriticalApplyMinIntervalMs) {
    if (g_last_geometry_critical_apply_ms.compare_exchange_weak(lastMs, nowMs)) {
      g_scheduled_low_priority_update = false;
      ArmStyleFollowupPasses(hTaskbarWnd);
      g_suppress_low_priority_apply_until_ms =
          nowMs + kGeometryCriticalLowPrioritySuppressionMs;
      ApplySettingsDebounced(1);
      if (hTaskbarWnd && IsWindow(hTaskbarWnd)) {
        QueueTaskbarAnimationFollowup(hTaskbarWnd);
      }
      return;
    }
  }
  ArmStyleFollowupPasses(hTaskbarWnd);
}
void ScheduleInitialExplorerStyleApply() {
  ApplySettingsDebounced(kInitialExplorerStyleDelayMs);
}
bool IsWeirdFrameworkElement(winrt::Windows::UI::Xaml::FrameworkElement const& element) {
  if (!element) return true;
  try {
    auto transform = element.TransformToVisual(nullptr);
    winrt::Windows::Foundation::Rect rect = transform.TransformBounds(
        winrt::Windows::Foundation::Rect(0, 0, element.ActualWidth(), element.ActualHeight()));
    return rect.Width <= 0.0 || rect.Height <= 0.0 || rect.X < -kLayoutToleranceDip || rect.Y < -kLayoutToleranceDip;
  } catch (...) {
    // Overflow/recycled taskbar elements can briefly be disconnected from the
    // visual tree while Explorer is rebuilding the task list. Treat them as
    // invalid instead of letting a transient XAML exception take down Explorer.
    return true;
  }
}
bool IsTaskbarWidgetsEnabled() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
                      0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        if (RegQueryValueExW(hKey, L"TaskbarDa", nullptr, nullptr,
                             reinterpret_cast<LPBYTE>(&value), &size) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return value == 1;
        }
        RegCloseKey(hKey);
    }
    return false;
}
static float SnapToPhysicalPixel(float value, float rasterizationScale = 1.0f) {
  if (rasterizationScale <= 0.0f) {
    rasterizationScale = 1.0f;
  }
  float scaledValue = value * rasterizationScale;
  float snappedScaledValue =
      (scaledValue >= 0.0f)
          ? static_cast<float>(static_cast<long>(scaledValue + 0.5f))
          : -static_cast<float>(static_cast<long>(-scaledValue + 0.5f));
  return snappedScaledValue / rasterizationScale;
}
static float GetRasterizationScale(FrameworkElement const& element) {
  if (element) {
    auto xamlRoot = element.XamlRoot();
    if (xamlRoot) {
      float rasterizationScale = static_cast<float>(xamlRoot.RasterizationScale());
      if (rasterizationScale > 0.0f) {
        return rasterizationScale;
      }
    }
  }
  return 1.0f;
}
using StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_t = void(WINAPI*)(void* pThis, winrt::Windows::Foundation::Size param1);
StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_t StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original;
// Fork addition: set while the classic Start menu sets its window region, so
// RecordStartMenuFrameFromRegionTai leaves that region to this hook, which
// has handled the classic Start menu all along.
thread_local bool g_inStartDockedUpdateWindowRegionTai = false;
void WINAPI StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Hook(void* pThis, winrt::Windows::Foundation::Size param1) {
 if (StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original) {
    g_inStartDockedUpdateWindowRegionTai = true;
    StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original(pThis, param1);
    g_inStartDockedUpdateWindowRegionTai = false;
  }
    Wh_Log(L"Method called: StartDocked__StartSizingFrame_UpdateWindowRegion (Width: %.2f, Height: %.2f)", param1.Width, param1.Height);
  const int measuredStartMenuWidth = static_cast<int>(param1.Width + 0.5f);
  if (measuredStartMenuWidth > 0 && g_lastRecordedStartMenuWidth != measuredStartMenuWidth) {
    g_lastRecordedStartMenuWidth = measuredStartMenuWidth;
    Wh_SetIntValue(L"lastRecordedStartMenuWidth", g_lastRecordedStartMenuWidth);
  }
}
std::atomic<int64_t> g_update_flag_set_time_ms = 0;
int64_t NowMs() { return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
void ResetFlagAfterDelay() {
  std::this_thread::sleep_for(std::chrono::milliseconds(kScheduledLowPriorityFlagTtlMs));
  int64_t now = NowMs();
  int64_t set_time = g_update_flag_set_time_ms.load();
  if (g_scheduled_low_priority_update && (now - set_time >= kScheduledLowPriorityFlagTtlMs)) {
    g_scheduled_low_priority_update = false;
  }
}
void ApplySettingsFromTaskbarThreadIfRequired() {
  if (!g_unloading && DelayedApplyNowMs() < g_suppress_low_priority_apply_until_ms.load()) {
    return;
  }
  if (!g_scheduled_low_priority_update.exchange(true)) {
    g_update_flag_set_time_ms = NowMs();
    Wh_Log(L"Scheduled low priority update");
    ApplySettingsDebounced(-1);
  }
}
void SetDividerForElement(FrameworkElement const& element, float const& panelHeight, bool dividerVisible, bool dividerShouldBeOnLeft = g_settings.userDefinedDividerLeftAligned) {
  if (!element) return;
  if (panelHeight <= 0.0f) return;
  auto visual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(element);
  if (!visual) return;
  auto compositor = visual.Compositor();
  if (!compositor) return;
  auto shapeVisual = compositor.CreateShapeVisual();
  if (!shapeVisual) return;
  dividerVisible = dividerVisible && !g_unloading;
  if (dividerVisible) {
    auto lineGeometry = compositor.CreateLineGeometry();
    if (!lineGeometry) return;
    auto lineShape = compositor.CreateSpriteShape(lineGeometry);
    if (!lineShape) return;
    float borderThicknessFloat = static_cast<float>(g_settings.userDefinedAppsDividerThickness) * 2.0f;
    float scaledHeight = panelHeight * g_settings.userDefinedAppsDividerVerticalScale;
    float yOffset = (panelHeight - scaledHeight) * 0.5f;
    auto size = visual.Size();
    float xOffset = (dividerShouldBeOnLeft) ? 0.0f : (size.x - borderThicknessFloat / 2.0f);
    shapeVisual.Size({borderThicknessFloat, scaledHeight});
    shapeVisual.Offset({xOffset, yOffset, 0.0f});
    lineGeometry.Start({0.0f, 0.0f});
    lineGeometry.End({0.0f, scaledHeight});
    winrt::Windows::UI::Color borderColor = {g_settings.userDefinedTaskbarBorderOpacity, static_cast<BYTE>(g_settings.borderColorR), static_cast<BYTE>(g_settings.borderColorG), static_cast<BYTE>(g_settings.borderColorB)};
    auto strokeBrush = compositor.CreateColorBrush(borderColor);
    if (!strokeBrush) return;
    lineShape.StrokeBrush(strokeBrush);
    lineShape.StrokeThickness(borderThicknessFloat);
    shapeVisual.Shapes().Append(lineShape);
  }
  winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(element, shapeVisual);
}
// Fork addition: a tray size of 0 is left to Windows. These are the values
// Windows had on the tray's elements before the mod changed them, so that
// setting a size back to 0, and turning the mod off, puts them back. Only used
// on the taskbar thread, which all taskbars share.
enum class TrayPropertyTai {
  ButtonWidth,
  ButtonHeight,
  ButtonCornerRadius,
  IconWidth,
  IconHeight,
  IconFontSize,
};
struct TrayOriginalTai {
  TrayPropertyTai property;
  uintptr_t elementIdentity;
  winrt::weak_ref<FrameworkElement> element;
  // ReadLocalValue's result: DependencyProperty::UnsetValue() when Windows had
  // no value on the element itself.
  winrt::Windows::Foundation::IInspectable value;
};
[[clang::no_destroy]] std::optional<std::vector<TrayOriginalTai>>
    g_trayOriginalsTai{std::in_place};
DependencyProperty GetTrayDependencyPropertyTai(TrayPropertyTai property) {
  switch (property) {
    case TrayPropertyTai::ButtonWidth:
    case TrayPropertyTai::IconWidth:
      return FrameworkElement::WidthProperty();
    case TrayPropertyTai::ButtonHeight:
    case TrayPropertyTai::IconHeight:
      return FrameworkElement::HeightProperty();
    case TrayPropertyTai::ButtonCornerRadius:
      return Controls::Grid::CornerRadiusProperty();
    case TrayPropertyTai::IconFontSize:
      break;
  }
  return Controls::TextBlock::FontSizeProperty();
}
// Whether the settings ask for a value of the mod's. The buttons get the
// taskbar's height and the task buttons' corners with either size set.
bool IsTrayPropertySetByModTai(TrayPropertyTai property) {
  const bool buttonSize = g_settings.userDefinedTrayButtonSize > 0;
  const bool iconSize = g_settings.userDefinedTrayIconSize > 0;
  switch (property) {
    case TrayPropertyTai::ButtonWidth:
      return buttonSize;
    case TrayPropertyTai::ButtonHeight:
    case TrayPropertyTai::ButtonCornerRadius:
      return buttonSize || iconSize;
    default:
      return iconSize;
  }
}
void SetTrayPropertyTai(FrameworkElement const& element,
                        TrayPropertyTai property,
                        winrt::Windows::Foundation::IInspectable const& value) {
  if (!g_trayOriginalsTai || !IsTrayPropertySetByModTai(property)) return;
  auto& originals = *g_trayOriginalsTai;
  try {
    const auto dependencyProperty = GetTrayDependencyPropertyTai(property);
    const uintptr_t identity = ObjectIdentityTai(element);
    const bool saved = std::any_of(
        originals.begin(), originals.end(), [&](auto const& original) {
          return original.property == property &&
                 original.elementIdentity == identity && original.element.get();
        });
    if (!saved) {
      std::erase_if(originals,
                    [](auto const& original) { return !original.element.get(); });
      originals.push_back({property, identity, winrt::make_weak(element),
                           element.ReadLocalValue(dependencyProperty)});
    }
    element.SetValue(dependencyProperty, value);
  } catch (...) {
    Wh_Log(L"[Tray] setting a size failed: %08X", winrt::to_hresult());
  }
}
// Puts Windows' values back where the settings no longer ask for the mod's.
void RestoreTrayPropertiesTai() {
  if (!g_trayOriginalsTai) return;
  std::erase_if(*g_trayOriginalsTai, [](auto const& original) {
    if (IsTrayPropertySetByModTai(original.property)) return false;
    try {
      if (auto element = original.element.get()) {
        RestoreLocalValueTai(element,
                             GetTrayDependencyPropertyTai(original.property),
                             original.value);
      }
    } catch (...) {
      Wh_Log(L"[Tray] restoring a size failed: %08X", winrt::to_hresult());
    }
    return true;
  });
}
void ChangeControlCenterIconSize(FrameworkElement const& systemTrayFrameGrid) {
  if (!g_settings.userDefinedTrayIconSize) return;
  const auto trayIconSize = winrt::box_value(static_cast<double>(g_settings.userDefinedTrayIconSize));
  if (auto ControlCenterButton = FindChildByName(systemTrayFrameGrid, L"ControlCenterButton")) {
    if (auto innerGrid = FindChildByClassName(ControlCenterButton, L"Windows.UI.Xaml.Controls.Grid")) {
      if (auto ContentPresenter = FindChildByName(innerGrid, L"ContentPresenter")) {
        if (auto innerItemPresenter = FindChildByClassName(ContentPresenter, L"Windows.UI.Xaml.Controls.ItemsPresenter")) {
          if (auto innerStackPanel = FindChildByClassName(innerItemPresenter, L"Windows.UI.Xaml.Controls.StackPanel")) {
            int childCount = Media::VisualTreeHelper::GetChildrenCount(innerStackPanel);
            for (int i = 0; i < childCount; ++i) {
              auto child = Media::VisualTreeHelper::GetChild(innerStackPanel, i).try_as<FrameworkElement>();
              if (!child) continue;
              auto SystemTrayIcon = FindChildByName(child, L"SystemTrayIcon");
              if (!SystemTrayIcon) continue;
              auto ContainerGrid = FindChildByName(SystemTrayIcon, L"ContainerGrid");
              if (!ContainerGrid) continue;
              auto ContentGrid = FindChildByName(ContainerGrid, L"ContentGrid");
              if (!ContentGrid) continue;
              auto TextIconContent = FindChildByClassName(ContentGrid, L"SystemTray.TextIconContent");
              if (!TextIconContent) continue;
              auto ContainerGridInner = FindChildByName(TextIconContent, L"ContainerGrid");
              if (!ContainerGridInner) continue;
              if (auto Layer = FindChildByName(ContainerGridInner, L"Underlay")) {
                if (auto InnerTextBlock = FindChildByName(Layer, L"InnerTextBlock")) {
                  SetTrayPropertyTai(InnerTextBlock, TrayPropertyTai::IconFontSize, trayIconSize);
                }
              }
              if (auto Layer = FindChildByName(ContainerGridInner, L"Base")) {
                if (auto InnerTextBlock = FindChildByName(Layer, L"InnerTextBlock")) {
                  SetTrayPropertyTai(InnerTextBlock, TrayPropertyTai::IconFontSize, trayIconSize);
                }
              }
              if (auto Layer = FindChildByName(ContainerGridInner, L"AccentOverlay")) {
                if (auto InnerTextBlock = FindChildByName(Layer, L"InnerTextBlock")) {
                  SetTrayPropertyTai(InnerTextBlock, TrayPropertyTai::IconFontSize, trayIconSize);
                }
              }
            }
          }
        }
      }
    }
  }
}
void ProcessStackPanelChildren(FrameworkElement const& stackPanel, float const& panelHeight) {
  if (!g_settings.userDefinedTrayIconSize && !g_settings.userDefinedTrayButtonSize) return;
  const auto trayIconSize = winrt::box_value(static_cast<double>(g_settings.userDefinedTrayIconSize));
  const auto trayButtonSize = winrt::box_value(static_cast<double>(g_settings.userDefinedTrayButtonSize));
  const auto taskbarHeight = winrt::box_value(static_cast<double>(g_settings.userDefinedTaskbarHeight));
  const double buttonCornerRadius = g_settings.userDefinedTaskButtonCornerRadius;
  const auto cornerRadius = winrt::box_value(CornerRadius{buttonCornerRadius, buttonCornerRadius, buttonCornerRadius, buttonCornerRadius});
  int childCount = Media::VisualTreeHelper::GetChildrenCount(stackPanel);
  for (int i = 0; i < childCount; ++i) {
    auto child = Media::VisualTreeHelper::GetChild(stackPanel, i).try_as<FrameworkElement>();
    if (!child) continue;
    auto notifyItemIcon = FindChildByName(child, L"NotifyItemIcon");
    if (!notifyItemIcon) continue;
    auto containerGrid = FindChildByName(notifyItemIcon, L"ContainerGrid");
    if (!containerGrid) continue;
    auto innerContentPresenter = FindChildByName(containerGrid, L"ContentPresenter");
    if (!innerContentPresenter) continue;
    auto contentGrid = FindChildByName(innerContentPresenter, L"ContentGrid");
    if (!contentGrid) continue;
    auto imageIconContent = FindChildByClassName(contentGrid, L"SystemTray.ImageIconContent");
    if (!imageIconContent) continue;
    auto innerContainerGrid = FindChildByName(imageIconContent, L"ContainerGrid");
    if (!innerContainerGrid) continue;
    auto image = FindChildByClassName(innerContainerGrid, L"Windows.UI.Xaml.Controls.Image");
    if (!image) continue;
    auto imageCtrl = image.try_as<winrt::Windows::UI::Xaml::Controls::Image>();
    if (!imageCtrl) continue;
    // Fork addition: see TrayOriginalTai.
    SetTrayPropertyTai(child, TrayPropertyTai::ButtonWidth, trayButtonSize);
    SetTrayPropertyTai(child, TrayPropertyTai::ButtonHeight, taskbarHeight);
    SetTrayPropertyTai(containerGrid, TrayPropertyTai::ButtonCornerRadius, cornerRadius);
    SetTrayPropertyTai(image, TrayPropertyTai::IconWidth, trayIconSize);
    SetTrayPropertyTai(image, TrayPropertyTai::IconHeight, trayIconSize);
  }
}
void StyleNativeDividerElement(winrt::Windows::UI::Xaml::FrameworkElement const& element) {
  if (!element) return;
  using namespace winrt::Windows::UI::Xaml::Hosting;
  using namespace winrt::Windows::Foundation::Numerics;
  element.Opacity(g_unloading ? 1.0f : std::min(1.0f, static_cast<float>(g_settings.userDefinedTaskbarBorderOpacity / 255.0f)));
  element.Width(std::max(0.0, g_settings.userDefinedAppsDividerThickness * 0.99));
  if (auto visual = ElementCompositionPreview::GetElementVisual(element)) {
    if (auto compositor = visual.Compositor()) {
      visual.CenterPoint({0.0f, static_cast<float>(element.ActualHeight()) / 2.0f, 0.0f});
      visual.Scale({1.0f, g_unloading ? 1.0f : g_settings.userDefinedAppsDividerVerticalScale, 1.0f});
    }
  }
  PCWSTR originalHex = Wh_GetStringSetting(L"Lines.TaskbarBorderColorHex");
  PCWSTR hex = originalHex;
  if (!hex || *hex == L'\0') {
    hex = L"#ffffff";
  }
  if (*hex == L'#') ++hex;
  std::wstring fillBrush = L"<SolidColorBrush Color=\"#" + std::wstring(hex) + L"\"/>";
  SetElementPropertyFromString(element, L"Windows.UI.Xaml.Shapes.Rectangle", L"Fill", fillBrush.c_str(), true);
  if (originalHex) {
    Wh_FreeStringSetting(originalHex);
  }
}
void InvalidateTaskbarButtonLayoutElement(FrameworkElement const& element) {
  if (!element) {
    return;
  }
  try {
    element.InvalidateMeasure();
    element.InvalidateArrange();
  } catch (...) {
  }
}
double GetEffectiveTaskbarButtonTargetWidth() {
  const double defaultWidth = g_smallIconSize
                                  ? kSystemSmallTaskbarButtonSize
                                  : kSystemMediumTaskbarButtonSize;
  return g_unloading
             ? defaultWidth
             : static_cast<double>(g_smallIconSize
                                       ? g_settings_tbiconsize.taskbarButtonWidthSmall
                                       : g_settings_tbiconsize.taskbarButtonWidth);
}
bool IsExpectedTaskbarButtonDimension(double value, double expected) {
  if (!std::isfinite(value) || value <= 0.0) {
    return false;
  }
  return std::abs(value - expected) <= kLayoutToleranceDip;
}
bool EnsureElementTaskbarButtonWidth(FrameworkElement const& element,
                                     double targetWidth,
                                     bool allowHardWidth) {
  if (!element) {
    return false;
  }
  bool changed = false;
  try {
    if (!IsExpectedTaskbarButtonDimension(element.MinWidth(), targetWidth)) {
      element.MinWidth(targetWidth);
      changed = true;
    }
    if (allowHardWidth) {
      if (!IsExpectedTaskbarButtonDimension(element.MaxWidth(), targetWidth)) {
        element.MaxWidth(targetWidth);
        changed = true;
      }
      const double currentWidth = element.Width();
      const double actualWidth = element.ActualWidth();
      const bool explicitWidthWrong =
          !std::isfinite(currentWidth) ||
          !IsExpectedTaskbarButtonDimension(currentWidth, targetWidth);
      const bool actualWidthWrong =
          actualWidth > 0.0 &&
          !IsExpectedTaskbarButtonDimension(actualWidth, targetWidth);
      if (explicitWidthWrong || actualWidthWrong) {
        element.Width(targetWidth);
        changed = true;
      }
    }
    if (changed) {
      InvalidateTaskbarButtonLayoutElement(element);
    }
  } catch (...) {
  }
  return changed;
}
bool IsStartButtonElement(FrameworkElement const& child,
                          winrt::hstring const& className) {
  if (!child || className != L"Taskbar.ExperienceToggleButton") {
    return false;
  }
  try {
    return Automation::AutomationProperties::GetAutomationId(child) == L"StartButton";
  } catch (...) {
    return false;
  }
}
bool ApplyTaskbarButtonSizeToElement(FrameworkElement const& child,
                                     winrt::hstring const& className) {
  if (!child) {
    return false;
  }
  const bool isTaskbarButton =
      className == L"Taskbar.TaskListButton" ||
      className == L"Taskbar.ExperienceToggleButton" ||
      className == L"Taskbar.OverflowToggleButton" ||
      className == L"Taskbar.SearchBoxButton";
  if (!isTaskbarButton) {
    return false;
  }
  const double targetWidth = static_cast<double>(g_settings.userDefinedTaskbarButtonSize);
  const bool allowHardWidth =
      className != L"Taskbar.SearchBoxButton" ||
      !FindChildByName(child, L"SearchBoxTextBlock");
  bool changed = EnsureElementTaskbarButtonWidth(child, targetWidth, allowHardWidth);
  FrameworkElement innerElementChild = nullptr;
  if (className == L"Taskbar.SearchBoxButton") {
    innerElementChild = FindChildByClassName(child, L"Taskbar.TaskListButtonPanel");
    if (!innerElementChild) {
      innerElementChild = FindChildByName(child, L"SearchBoxButtonRootPanel");
    }
  } else if (className == L"Taskbar.TaskListButton") {
    innerElementChild = FindChildByClassName(child, L"Taskbar.TaskListLabeledButtonPanel");
    if (!innerElementChild) {
      innerElementChild = FindChildByClassName(child, L"Taskbar.TaskListButtonPanel");
    }
  } else if (className == L"Taskbar.ExperienceToggleButton") {
    innerElementChild = FindChildByName(child, L"ExperienceToggleButtonRootPanel");
  } else if (className == L"Taskbar.OverflowToggleButton") {
    innerElementChild = FindChildByName(child, L"OverflowToggleButtonRootPanel");
  } else {
    innerElementChild = FindChildByClassName(child, L"Taskbar.TaskListButtonPanel");
  }
  if (innerElementChild) {
    changed = EnsureElementTaskbarButtonWidth(innerElementChild, targetWidth, allowHardWidth) || changed;
  }
  return changed;
}
// Fork addition. On newer Windows 11 builds (upstream issue #40) the system
// tray is no longer a sibling of Taskbar.TaskbarFrame in the XAML root. The
// root content is the TaskbarFrame itself, and SystemTray.SystemTrayFrame is
// the content of a Taskbar.TaskbarExtensionElement in TaskbarFrameRepeater: an
// item laid out at the right end of the task buttons' row. Search is an
// extension element too, with other content. m417z's taskbar-on-top 1.3.1 and
// taskbar-vertical 1.5.1 tell the two layouts apart the same way. Returns the
// SystemTrayFrame when element is the tray's item, else null.
FrameworkElement GetTrayItemFrameTai(FrameworkElement const& element,
                                     winrt::hstring const& className) {
  if (!element || className != L"Taskbar.TaskbarExtensionElement") {
    return nullptr;
  }
  try {
    auto contentControl = element.try_as<Controls::ContentControl>();
    auto content = contentControl
        ? contentControl.Content().try_as<FrameworkElement>()
        : nullptr;
    if (content &&
        winrt::get_class_name(content) == L"SystemTray.SystemTrayFrame") {
      return content;
    }
  } catch (...) {
  }
  return nullptr;
}
// Fork addition: the tray's item in TaskbarFrameRepeater, or null with the
// older layout. See GetTrayItemFrameTai. Its SystemTrayFrame goes to
// *trayFrame when that is given.
FrameworkElement FindTrayItemTai(FrameworkElement const& taskbarFrameRepeater,
                                 FrameworkElement* trayFrame) {
  FrameworkElement itemFrame = nullptr;
  FrameworkElement trayItem = nullptr;
  if (taskbarFrameRepeater) {
    trayItem = EnumChildElements(
        taskbarFrameRepeater, [&itemFrame](FrameworkElement child) {
          itemFrame = GetTrayItemFrameTai(child, winrt::get_class_name(child));
          return itemFrame != nullptr;
        });
  }
  if (trayFrame) {
    *trayFrame = trayItem ? itemFrame : nullptr;
  }
  return trayItem;
}
// Fork addition: see GetTrayItemFrameTai. The tray's item is laid out at the
// right end of TaskbarFrameRepeater, and the fork widens the repeater to its
// virtual surface, so the item's layout x changes each time the surface does,
// e.g. when a window opens or closes. The SystemTrayFrame's visual is offset
// back by that x after every layout pass, which pins the tray to the
// repeater's origin, and ApplyStyle positions the tray grid from there. Sums
// layout offsets only, never visual ones, so it doesn't feed on what it sets.
bool PinTrayFrameToRepeaterOriginTai(
    FrameworkElement const& trayFrame,
    FrameworkElement const& taskbarFrameRepeater,
    float* movedByX) {
  if (movedByX) {
    *movedByX = 0.0f;
  }
  if (!trayFrame || !taskbarFrameRepeater) {
    return false;
  }
  float layoutX = 0.0f;
  auto element = Media::VisualTreeHelper::GetParent(trayFrame)
                     .try_as<FrameworkElement>();
  for (int depth = 0; element && depth < 8; depth++) {
    if (element == taskbarFrameRepeater) {
      if (!std::isfinite(layoutX)) {
        return false;
      }
      auto visual = winrt::Windows::UI::Xaml::Hosting::
          ElementCompositionPreview::GetElementVisual(trayFrame);
      const auto offset = visual.Offset();
      if (std::abs(offset.x + layoutX) > 0.01f) {
        Wh_Log(L"[TrayLayout] tray frame x %.2f -> %.2f", offset.x, -layoutX);
        visual.Offset({-layoutX, offset.y, offset.z});
        if (movedByX) {
          *movedByX = -layoutX - offset.x;
        }
      }
      return true;
    }
    layoutX += element.ActualOffset().x;
    element = Media::VisualTreeHelper::GetParent(element)
                  .try_as<FrameworkElement>();
  }
  return false;
}
// Fork addition: see GetTrayItemFrameTai. Windows makes the transform of the
// tray's item relative to the taskbar frame whenever the item is prepared, so
// the tray would skip RootGrid's offset and scale, which move and shrink the
// island. Like m417z's taskbar-on-top 1.3.1, the item's ParentForTransform is
// cleared after each layout pass and restored on unload. The same pass pins
// the tray frame, see PinTrayFrameToRepeaterOriginTai.
struct TrayItemTransformTrackerTai {
  winrt::weak_ref<FrameworkElement> taskbarFrame;
  winrt::impl::event_revoker<
      IFrameworkElement,
      &winrt::impl::abi<IFrameworkElement>::type::remove_LayoutUpdated>
      layoutUpdatedRevoker;
  // What Windows had set, put back on unload.
  winrt::Windows::UI::Composition::Visual originalParentForTransform{nullptr};
  bool pinned{false};
};
// Only accessed from the taskbar thread, which is also where it's released on
// unload, rather than by a destructor at process exit.
[[clang::no_destroy]] std::optional<std::list<TrayItemTransformTrackerTai>>
    g_trayItemTransformTrackersTai{std::in_place};
FrameworkElement FindTrayItemOfTaskbarFrameTai(
    FrameworkElement const& taskbarFrame,
    FrameworkElement* taskbarFrameRepeater,
    FrameworkElement* trayFrame) {
  FrameworkElement child = taskbarFrame;
  if (!child || !(child = FindChildByName(child, L"RootGrid")) ||
      !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
    return nullptr;
  }
  if (taskbarFrameRepeater) {
    *taskbarFrameRepeater = child;
  }
  return FindTrayItemTai(child, trayFrame);
}
// Returns whether the tray frame is pinned.
bool UpdateTrayItemTransformTai(TrayItemTransformTrackerTai& tracker,
                                FrameworkElement const& taskbarFrame) {
  FrameworkElement taskbarFrameRepeater = nullptr;
  FrameworkElement trayFrame = nullptr;
  auto trayItem = FindTrayItemOfTaskbarFrameTai(
      taskbarFrame, &taskbarFrameRepeater, &trayFrame);
  if (!trayItem) {
    return false;
  }
  auto visual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
      GetElementVisual(trayItem);
  if (auto parentForTransform = visual.ParentForTransform()) {
    if (!tracker.originalParentForTransform) {
      tracker.originalParentForTransform = parentForTransform;
      Wh_Log(L"[TrayLayout] tray item implicit animations: %s",
             visual.ImplicitAnimations() ? L"yes" : L"none");
    }
    visual.ParentForTransform(nullptr);
    Wh_Log(L"[TrayLayout] cleared the tray item's ParentForTransform");
  }
  float movedByX = 0.0f;
  if (!PinTrayFrameToRepeaterOriginTai(trayFrame, taskbarFrameRepeater,
                                       &movedByX)) {
    return false;
  }
  // The first pin moves the tray away from where Windows drew it. Move the
  // tray grid back by as much, so that ApplyStyle's first tray animation
  // starts from there, as it does with the older layout.
  if (!tracker.pinned) {
    tracker.pinned = true;
    if (movedByX != 0.0f) {
      if (auto grid = FindChildByName(trayFrame, L"SystemTrayFrameGrid")) {
        auto gridVisual = winrt::Windows::UI::Xaml::Hosting::
            ElementCompositionPreview::GetElementVisual(grid);
        const auto gridOffset = gridVisual.Offset();
        gridVisual.Offset(
            {gridOffset.x - movedByX, gridOffset.y, gridOffset.z});
      }
    }
  }
  return true;
}
// Returns whether the tray frame is pinned.
bool TrackTrayItemTransformTai(FrameworkElement const& taskbarFrame) {
  if (!g_trayItemTransformTrackersTai || !taskbarFrame) {
    return false;
  }
  auto& trackers = *g_trayItemTransformTrackersTai;
  trackers.remove_if(
      [](auto const& tracker) { return !tracker.taskbarFrame.get(); });
  for (auto& tracker : trackers) {
    if (tracker.taskbarFrame.get() == taskbarFrame) {
      return UpdateTrayItemTransformTai(tracker, taskbarFrame);
    }
  }
  // List elements keep their address, and erasing one revokes its handler.
  auto& tracker = trackers.emplace_back();
  tracker.taskbarFrame = winrt::make_weak(taskbarFrame);
  tracker.layoutUpdatedRevoker = taskbarFrame.LayoutUpdated(
      winrt::auto_revoke_t{},
      [trackerPtr = &tracker](
          winrt::Windows::Foundation::IInspectable const&,
          winrt::Windows::Foundation::IInspectable const&) {
        if (g_unloading) {
          return;
        }
        try {
          if (auto frame = trackerPtr->taskbarFrame.get()) {
            UpdateTrayItemTransformTai(*trackerPtr, frame);
          }
        } catch (...) {
          HRESULT hr = winrt::to_hresult();
          Wh_Log(L"[TrayLayout] LayoutUpdated error %08X", hr);
        }
      });
  return UpdateTrayItemTransformTai(tracker, taskbarFrame);
}
// Revokes the LayoutUpdated handlers, so it has to run on the taskbar thread.
void RestoreTrayItemTransformsTai() {
  if (!g_trayItemTransformTrackersTai) {
    return;
  }
  for (auto& tracker : *g_trayItemTransformTrackersTai) {
    tracker.layoutUpdatedRevoker.revoke();
    auto taskbarFrame = tracker.taskbarFrame.get();
    if (!taskbarFrame) {
      continue;
    }
    try {
      FrameworkElement trayFrame = nullptr;
      auto trayItem =
          FindTrayItemOfTaskbarFrameTai(taskbarFrame, nullptr, &trayFrame);
      if (!trayItem) {
        continue;
      }
      if (tracker.originalParentForTransform) {
        winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
            GetElementVisual(trayItem)
                .ParentForTransform(tracker.originalParentForTransform);
      }
      // Back to where layout puts it.
      auto frameVisual = winrt::Windows::UI::Xaml::Hosting::
          ElementCompositionPreview::GetElementVisual(trayFrame);
      const auto offset = frameVisual.Offset();
      frameVisual.Offset({trayFrame.ActualOffset().x, offset.y, offset.z});
    } catch (...) {
      HRESULT hr = winrt::to_hresult();
      Wh_Log(L"[TrayLayout] restore error %08X", hr);
    }
  }
  g_trayItemTransformTrackersTai.reset();
}
// Fork addition: a pass on one taskbar that the mod asks for itself.
//
// ApplyStyle runs from the calls of Windows' that the mod hooks, and mostly at
// most once in 200 ms on each taskbar. Two places need a pass at a time of their
// own: TaskbarRowWatchTai when a taskbar's buttons have changed, and
// TaskbarClipHoldTai when its clip can be cut. They send the taskbar's window a
// message, posted or from a timer, which the window procedure hooks turn into a
// pass. Neither holds a pointer into the mod, so one still on its way when the
// mod is unloaded does nothing.
constexpr UINT_PTR kTaskbarPassTimerIdTai = 0x54414950;
static UINT GetTaskbarPassMessageTai() {
  static const UINT message =
      RegisterWindowMessageW(L"Windhawk_TaskbarPass_" WH_MOD_ID);
  return message;
}
// The taskbar that asked for the pass now running.
thread_local HWND g_taskbarPassWindowTai = nullptr;
// To be called on the taskbar thread, which owns the window. A delayed request
// replaces the one before it.
static void RequestTaskbarPassTai(HWND taskbarWindow, int64_t delayMs) {
  if (g_unloading || !taskbarWindow) {
    return;
  }
  if (delayMs > 0) {
    SetTimer(taskbarWindow, kTaskbarPassTimerIdTai, static_cast<UINT>(delayMs),
             nullptr);
  } else {
    PostMessageW(taskbarWindow, GetTaskbarPassMessageTai(), 0, 0);
  }
}
// From TrayUI_WndProc_Hook and CSecondaryTray_v_WndProc_Hook, for every
// message, after it was handled.
static bool HandleTaskbarPassMessageTai(HWND taskbarWindow,
                                        UINT Msg,
                                        WPARAM wParam) {
  if (Msg == WM_TIMER && wParam == kTaskbarPassTimerIdTai) {
    KillTimer(taskbarWindow, kTaskbarPassTimerIdTai);
  } else if (Msg < 0xC000 || Msg != GetTaskbarPassMessageTai()) {
    return false;
  }
  if (!g_unloading) {
    g_taskbarPassWindowTai = taskbarWindow;
    ApplySettingsFromTaskbarThread();
    g_taskbarPassWindowTai = nullptr;
  }
  return true;
}
// On unload, on the taskbar thread.
static void StopTaskbarPassTimersTai() {
  EnumThreadWindows(
      GetCurrentThreadId(),
      [](HWND window, LPARAM) -> BOOL {
        if (IsTaskbarWindowClassTai(window)) {
          KillTimer(window, kTaskbarPassTimerIdTai);
        }
        return TRUE;
      },
      0);
}
// Fork addition: a pass as soon as a taskbar's row of buttons has changed.
//
// Windows takes a closed window's button out of the row about 200 ms after the
// window closed, once its icon has slid out. Nothing that the mod hooks is
// called then. The passes that follow a closing window
// (QueueTaskbarAnimationFollowup) could be over by then, and each of them gets
// only one taskbar past ApplyStyle's limit of one pass in 200 ms. So an island
// could keep an empty slot where the button had been, or shrink while its
// buttons stayed where they were, cut off at its end, until something else
// brought a pass. XAML raises LayoutUpdated after each layout: the row is
// compared with the one the last pass saw, and a change asks for a pass.
struct TaskbarRowTai {
  // The buttons, and the tray where it is among them (see
  // GetTrayItemFrameTai).
  int items = 0;
  double width = 0.0;
  // What Windows centres the row on: the virtual layout surface.
  double surfaceWidth = 0.0;
};
struct TaskbarRowWatchTai {
  // From the last pass.
  HWND taskbarWindow = nullptr;
  TaskbarRowTai row;
  // When the pass was asked for that has not come yet, by DelayedApplyNowMs.
  int64_t requestedMs = 0;
  // See kTaskbarRowPassCostMsTai.
  int64_t passesPaidMs = 0;
  // The LayoutUpdated events so far.
  uint64_t layouts = 0;
  // See GetTaskbarRowSurfaceWidthTai: the surface width that the passes ask
  // for, and since when.
  double surfaceWidth = 0.0;
  uint64_t surfaceLayouts = 0;
  int64_t surfaceMs = 0;
};
// A row that never settles would bring a pass with every frame. So each pass
// costs 100 ms, and with more than 6 s to pay off they come slower. That is
// 60 passes in a row, but ten a second in the long run.
constexpr int kTaskbarRowPassCostMsTai = 100;
constexpr int kTaskbarRowPassDebtMsTai = 6000;
constexpr int kTaskbarRowSlowPassMsTai = 200;
// A request without a pass for this long is taken for lost.
constexpr int kTaskbarRowPassTimeoutMsTai = 500;
constexpr int kTaskbarSurfaceLayoutWaitMsTai = 300;
static TaskbarRowTai MeasureTaskbarRowTai(FrameworkElement const& repeater) {
  TaskbarRowTai row;
  row.surfaceWidth = repeater.ActualWidth();
  const int childrenCount = Media::VisualTreeHelper::GetChildrenCount(repeater);
  for (int i = 0; i < childrenCount; i++) {
    auto child = Media::VisualTreeHelper::GetChild(repeater, i)
                     .try_as<FrameworkElement>();
    if (!child) {
      continue;
    }
    // Not the buttons kept off screen for reuse. See CaptureChildrenLayoutTai.
    const auto offset = child.ActualOffset();
    const double width = child.ActualWidth();
    if (!std::isfinite(offset.x) || offset.x < -kLayoutToleranceDip ||
        !std::isfinite(width) || width <= 0.0) {
      continue;
    }
    row.items++;
    row.width += width;
  }
  return row;
}
// From the repeater's LayoutUpdated event.
static void CheckTaskbarRowTai(TaskbarRowWatchTai& watch,
                               FrameworkElement const& repeater) {
  watch.layouts++;
  const int64_t nowMs = DelayedApplyNowMs();
  // One request at a time: the pass it brings sees the latest row.
  if (!watch.taskbarWindow || !g_initial_style_apply_completed ||
      (watch.requestedMs &&
       nowMs - watch.requestedMs < kTaskbarRowPassTimeoutMsTai)) {
    return;
  }
  const TaskbarRowTai row = MeasureTaskbarRowTai(repeater);
  if (row.items == watch.row.items &&
      std::abs(row.width - watch.row.width) <= kLayoutToleranceDip &&
      std::abs(row.surfaceWidth - watch.row.surfaceWidth) <=
          kLayoutToleranceDip) {
    return;
  }
  Wh_Log(L"[Row] %p: %d items %.2f wide on %.2f, the last pass saw %d items "
         L"%.2f wide on %.2f",
         watch.taskbarWindow, row.items, row.width, row.surfaceWidth,
         watch.row.items, watch.row.width, watch.row.surfaceWidth);
  watch.passesPaidMs =
      std::max(watch.passesPaidMs, nowMs) + kTaskbarRowPassCostMsTai;
  watch.requestedMs = nowMs;
  RequestTaskbarPassTai(watch.taskbarWindow,
                        watch.passesPaidMs - nowMs > kTaskbarRowPassDebtMsTai
                            ? kTaskbarRowSlowPassMsTai
                            : 0);
}
// The width that the row is going to be centred on. XAML lays the surface out
// at the width a pass asks for (see ApplyVirtualTaskbarLayoutSurface) only
// after the pass, and until then the repeater has its old width. Placed by that
// one, the row kept its place in the pass that moved the island, and followed
// in a later pass, if one came.
static double GetTaskbarRowSurfaceWidthTai(TaskbarRowWatchTai* watch,
                                           double requestedWidth,
                                           double actualWidth) {
  if (!watch) {
    return actualWidth;
  }
  const int64_t nowMs = DelayedApplyNowMs();
  if (std::abs(watch->surfaceWidth - requestedWidth) > kLayoutToleranceDip) {
    watch->surfaceWidth = requestedWidth;
    watch->surfaceLayouts = watch->layouts;
    watch->surfaceMs = nowMs;
  }
  // XAML rounds the width to whole pixels.
  if (std::abs(actualWidth - requestedWidth) <= 1.0) {
    return actualWidth;
  }
  // If a layout did not bring the width asked for, it is not coming. The event
  // may have been for another taskbar's layout, though, so wait a little.
  const bool notComing =
      watch->layouts != watch->surfaceLayouts &&
      nowMs - watch->surfaceMs >= kTaskbarSurfaceLayoutWaitMsTai;
  return notComing ? actualWidth : requestedWidth;
}
// Fork addition. Since Windows' newer taskbar layout (see GetTrayItemFrameTai)
// a task button often comes back after a virtual desktop switch without its
// icon: the button, its Icon element and the element's size are all there,
// but the image isn't drawn. It happens with the mod disabled too, to the
// buttons of running apps, not to pinned buttons that stay on every desktop.
// Hiding the icon for a moment makes XAML draw it, which is how yezhiyi9670's
// Taskbar Disappearing Icon Fix handled the same bug on older Windows 11
// builds. Here it's done each time a button comes back on screen
// (TaskbarFrameRepeater reuses buttons) or gets a new image: a LayoutUpdated
// handler collapses the icon, and a CompositionTarget::Rendering handler shows
// it again two frames later. It has to stay hidden for a drawn frame: shown
// again in the next layout pass, within the same frame, it stayed blank. Both
// handlers are removed on unload, on the taskbar thread they run on, so
// nothing is left to run once the mod is gone.
//
// The button template's DefaultIconStates group collapses Icon and shows
// DefaultIcon, a placeholder, while an app's icon loads, and when it leaves
// that state it puts back the Icon visibility it found on entering it. If it
// enters it while the refresh has the icon collapsed, that collapsed value is
// what it puts back, and the icon stays hidden on that button element, which
// the repeater then reuses for other apps (1.5.282, mostly while the taskbar
// was auto-hidden). So the refresh leaves an icon to Windows while DefaultIcon
// is shown, and the scan gives the icon back to a button that shows neither
// (RepairHiddenTaskButtonIconTai), also to buttons left so by 1.5.282.
//
// Windows slides the icon of a new button in from below its place: it sets
// the Icon element's Translation to an offset and animates it back to zero
// (SharedAnimations::StartItemEntranceAnimation in Taskbar.View.dll), at the
// moment the refresh collapses a button that has just come on screen. Collapsed
// meanwhile, the icon could stay at that offset, below its place, where the
// island cut it off: an empty slot with a sliver of the icon at its bottom edge,
// seen while many windows were opening. So an icon with an offset isn't
// collapsed, and one still offset well after its slide should have ended is put
// back in place (CheckSlidingTaskButtonIconsTai).
struct TaskButtonIconStateTai {
  winrt::weak_ref<Controls::Image> icon;
  // The image last seen, held so its address can't be reused by another one.
  Media::ImageSource source{nullptr};
  uint64_t lastSeenPass{0};
  // Collapsed by the refresh, to be shown again two frames later.
  bool collapsed{false};
  // The icon's own Visibility value from before the refresh, or UnsetValue.
  winrt::Windows::Foundation::IInspectable localVisibility{nullptr};
  // RepairHiddenTaskButtonIconTai's limit: repairs since repairWindowStart.
  std::chrono::steady_clock::time_point repairWindowStart{};
  int repairs{0};
  // Since when the icon has been seen with an offset, sliding in, if it has.
  std::optional<std::chrono::steady_clock::time_point> slidingSince;
  // The icon's button, for the log.
  winrt::weak_ref<FrameworkElement> button;
};
struct TaskButtonIconTrackerTai {
  winrt::weak_ref<FrameworkElement> repeater;
  winrt::impl::event_revoker<
      IFrameworkElement,
      &winrt::impl::abi<IFrameworkElement>::type::remove_LayoutUpdated>
      layoutUpdatedRevoker;
  uint64_t pass{0};
  // Keyed by the Icon element's ABI pointer.
  std::unordered_map<void*, TaskButtonIconStateTai> icons;
  // Served by the same LayoutUpdated handler.
  TaskbarRowWatchTai rowWatch;
};
// Only accessed from the taskbar thread, which is also where it's released on
// unload, rather than by a destructor at process exit.
[[clang::no_destroy]] std::optional<std::list<TaskButtonIconTrackerTai>>
    g_taskButtonIconTrackersTai{std::in_place};
// While icons are collapsed or sliding in: the CompositionTarget::Rendering
// handler that shows them again and checks the sliding ones, and the frames it
// has seen since the last one collapsed.
winrt::event_token g_taskButtonIconRenderingTokenTai{};
int g_taskButtonIconFramesTai = 0;
constexpr int kTaskButtonIconHiddenFramesTai = 2;
bool g_taskButtonIconsCollapsedTai = false;
int g_taskButtonIconsSlidingTai = 0;
// Windows' slide takes about half a second, delay included. An icon still
// offset after this long is put back in place.
constexpr auto kTaskButtonIconSlideTimeTai = std::chrono::milliseconds(1500);
// RepairHiddenTaskButtonIconTai gives up on an icon repaired this often within
// kTaskButtonIconRepairWindowTai.
constexpr int kTaskButtonIconRepairsPerWindowTai = 3;
constexpr auto kTaskButtonIconRepairWindowTai = std::chrono::minutes(1);
// The element's own Visibility value, if it has a plain one.
std::optional<Visibility> GetLocalVisibilityTai(UIElement const& element) {
  auto value = element.ReadLocalValue(UIElement::VisibilityProperty());
  if (!value || value == DependencyProperty::UnsetValue()) {
    return std::nullopt;
  }
  if (auto reference =
          value.try_as<winrt::Windows::Foundation::IReference<Visibility>>()) {
    return reference.Value();
  }
  if (auto reference =
          value.try_as<winrt::Windows::Foundation::IReference<int32_t>>()) {
    return static_cast<Visibility>(reference.Value());
  }
  return std::nullopt;
}
// The placeholder icon next to Icon in the button template, if there is one.
FrameworkElement FindDefaultTaskButtonIconTai(FrameworkElement const& iconPanel) {
  return iconPanel ? FindChildByName(iconPanel, L"DefaultIcon") : nullptr;
}
// For the log: the current state of the button template's DefaultIconStates.
std::wstring DescribeDefaultIconStateTai(FrameworkElement const& iconPanel) {
  try {
    for (auto const& group : VisualStateManager::GetVisualStateGroups(iconPanel)) {
      if (group.Name() == L"DefaultIconStates") {
        auto current = group.CurrentState();
        return current ? std::wstring(current.Name()) : L"none";
      }
    }
  } catch (...) {
  }
  return L"?";
}
std::wstring GetTaskButtonNameTai(FrameworkElement const& button) {
  try {
    return winrt::unbox_value_or<winrt::hstring>(
               button.GetValue(Automation::AutomationProperties::NameProperty()),
               L"")
        .c_str();
  } catch (...) {
    return L"";
  }
}
enum class TaskButtonIconShowResultTai { kShown, kLeftToPlaceholder, kChanged };
TaskButtonIconShowResultTai ShowRefreshedTaskButtonIconTai(
    TaskButtonIconStateTai& state,
    Controls::Image const& icon) {
  state.collapsed = false;
  auto localVisibility = std::exchange(state.localVisibility, nullptr);
  // Leave it if something else has set another value since. Checked on the
  // value set, not on the visibility, which an animation can override.
  if (GetLocalVisibilityTai(icon) != Visibility::Collapsed) {
    return TaskButtonIconShowResultTai::kChanged;
  }
  // Windows has the icon hidden while it shows the placeholder, and may put
  // back this collapsed value afterwards; the scan repairs that.
  auto defaultIcon = FindDefaultTaskButtonIconTai(
      Media::VisualTreeHelper::GetParent(icon).try_as<FrameworkElement>());
  if (defaultIcon && defaultIcon.Visibility() == Visibility::Visible) {
    return TaskButtonIconShowResultTai::kLeftToPlaceholder;
  }
  if (!localVisibility || localVisibility == DependencyProperty::UnsetValue()) {
    icon.ClearValue(UIElement::VisibilityProperty());
  } else {
    icon.SetValue(UIElement::VisibilityProperty(), localVisibility);
  }
  return TaskButtonIconShowResultTai::kShown;
}
void RemoveTaskButtonIconRenderingTai() {
  if (g_taskButtonIconRenderingTokenTai) {
    try {
      Media::CompositionTarget::Rendering(
          std::exchange(g_taskButtonIconRenderingTokenTai, {}));
    } catch (...) {
      HRESULT hr = winrt::to_hresult();
      Wh_Log(L"[IconRefresh] Rendering removal error %08X", hr);
    }
  }
}
void EnsureTaskButtonIconRenderingTai();
// Whether Windows has the icon offset from its place, sliding it in (see
// TaskButtonIconStateTai).
bool IsTaskButtonIconOffsetTai(winrt::Windows::Foundation::Numerics::float3 const& t) {
  constexpr float kTolerance = 0.01f;
  return std::abs(t.x) > kTolerance || std::abs(t.y) > kTolerance ||
         std::abs(t.z) > kTolerance;
}
// Watches an icon Windows is sliding in, if it is. Returns whether it is.
bool StartWatchingSlidingTaskButtonIconTai(TaskButtonIconStateTai& state,
                                           Controls::Image const& icon) {
  if (state.slidingSince) {
    return true;
  }
  const auto translation = icon.Translation();
  if (!IsTaskButtonIconOffsetTai(translation)) {
    return false;
  }
  state.slidingSince = std::chrono::steady_clock::now();
  g_taskButtonIconsSlidingTai++;
  EnsureTaskButtonIconRenderingTai();
  return true;
}
// Shows every icon the refresh collapsed.
void ShowCollapsedTaskButtonIconsTai() {
  g_taskButtonIconsCollapsedTai = false;
  if (!g_taskButtonIconTrackersTai) {
    return;
  }
  int sliding = 0;
  int shown = 0;
  int leftToPlaceholder = 0;
  int changed = 0;
  for (auto& tracker : *g_taskButtonIconTrackersTai) {
    for (auto& [key, state] : tracker.icons) {
      if (!state.collapsed) {
        continue;
      }
      try {
        if (auto icon = state.icon.get()) {
          switch (ShowRefreshedTaskButtonIconTai(state, icon)) {
            case TaskButtonIconShowResultTai::kShown:
              shown++;
              // Windows may have started sliding it in while it was hidden.
              if (StartWatchingSlidingTaskButtonIconTai(state, icon)) {
                sliding++;
              }
              break;
            case TaskButtonIconShowResultTai::kLeftToPlaceholder:
              leftToPlaceholder++;
              break;
            case TaskButtonIconShowResultTai::kChanged:
              changed++;
              break;
          }
        } else {
          state.collapsed = false;
          state.localVisibility = nullptr;
        }
      } catch (...) {
        state.collapsed = false;
        state.localVisibility = nullptr;
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"[IconRefresh] show error %08X", hr);
      }
    }
  }
  if (leftToPlaceholder > 0 || changed > 0) {
    Wh_Log(L"[IconRefresh] %d shown again after %d frames, %d left hidden "
           L"behind the placeholder icon, %d changed meanwhile",
           shown, g_taskButtonIconFramesTai, leftToPlaceholder, changed);
  } else if (shown > 0) {
    Wh_Log(L"[IconRefresh] %d shown again after %d frames", shown,
           g_taskButtonIconFramesTai);
  }
  if (sliding > 0) {
    Wh_Log(L"[IconRefresh] Windows started sliding %d of them in meanwhile",
           sliding);
  }
}
// Gives the icon back to a button that shows neither it nor DefaultIcon (see
// TaskButtonIconStateTai). Only a collapsed value set on the icon itself is
// cleared, and only a few times a minute per icon, in case Windows ever hides
// an icon that way on purpose. Returns whether it cleared one.
bool RepairHiddenTaskButtonIconTai(TaskButtonIconStateTai* state,
                                   Controls::Image const& icon,
                                   FrameworkElement const& iconPanel,
                                   FrameworkElement const& button,
                                   bool log) {
  if (GetLocalVisibilityTai(icon) != Visibility::Collapsed) {
    return false;
  }
  // Without the placeholder this isn't the template described above.
  auto defaultIcon = FindDefaultTaskButtonIconTai(iconPanel);
  if (!defaultIcon) {
    static bool logged = false;
    if (!std::exchange(logged, true)) {
      Wh_Log(L"[IconRefresh] %s: no DefaultIcon in the button, hidden icons "
             L"aren't repaired",
             GetTaskButtonNameTai(button).c_str());
    }
    return false;
  }
  if (defaultIcon.Visibility() == Visibility::Visible) {
    return false;
  }
  if (state) {
    const auto now = std::chrono::steady_clock::now();
    if (now - state->repairWindowStart >= kTaskButtonIconRepairWindowTai) {
      state->repairWindowStart = now;
      state->repairs = 0;
    }
    if (state->repairs >= kTaskButtonIconRepairsPerWindowTai) {
      return false;
    }
    if (++state->repairs == kTaskButtonIconRepairsPerWindowTai) {
      Wh_Log(L"[IconRefresh] %s: icon repaired %d times within a minute, "
             L"left alone for the rest of it",
             GetTaskButtonNameTai(button).c_str(),
             kTaskButtonIconRepairsPerWindowTai);
    }
  }
  icon.ClearValue(UIElement::VisibilityProperty());
  if (log) {
    Wh_Log(L"[IconRefresh] %s: icon was left hidden (DefaultIconStates %s), "
           L"%s",
           GetTaskButtonNameTai(button).c_str(),
           DescribeDefaultIconStateTai(iconPanel).c_str(),
           icon.Visibility() == Visibility::Visible ? L"shown again"
                                                    : L"still hidden");
  }
  return true;
}
// Stops watching the icons that have slid in, and puts back in place the ones
// still offset kTaskButtonIconSlideTimeTai after they were first seen so.
void CheckSlidingTaskButtonIconsTai() {
  int sliding = 0;
  if (g_taskButtonIconTrackersTai) {
    const auto now = std::chrono::steady_clock::now();
    for (auto& tracker : *g_taskButtonIconTrackersTai) {
      for (auto& [key, state] : tracker.icons) {
        if (!state.slidingSince) {
          continue;
        }
        try {
          auto icon = state.icon.get();
          if (!icon) {
            state.slidingSince.reset();
            continue;
          }
          const auto elapsedMs =
              std::chrono::duration_cast<std::chrono::milliseconds>(
                  now - *state.slidingSince)
                  .count();
          const auto translation = icon.Translation();
          auto button = state.button.get();
          if (!IsTaskButtonIconOffsetTai(translation)) {
            state.slidingSince.reset();
            Wh_Log(L"[IconRefresh] %s: slid in within %lld ms",
                   button ? GetTaskButtonNameTai(button).c_str() : L"?",
                   static_cast<long long>(elapsedMs));
            continue;
          }
          if (now - *state.slidingSince < kTaskButtonIconSlideTimeTai) {
            sliding++;
            continue;
          }
          state.slidingSince.reset();
          icon.Translation({0.0f, 0.0f, 0.0f});
          Wh_Log(L"[IconRefresh] %s: icon still (%.1f, %.1f) off its place "
                 L"after %lld ms, put back",
                 button ? GetTaskButtonNameTai(button).c_str() : L"?",
                 translation.x, translation.y,
                 static_cast<long long>(elapsedMs));
        } catch (...) {
          state.slidingSince.reset();
          HRESULT hr = winrt::to_hresult();
          Wh_Log(L"[IconRefresh] slide check error %08X", hr);
        }
      }
    }
  }
  g_taskButtonIconsSlidingTai = sliding;
}
// Every frame while icons are collapsed or sliding in: shows the collapsed
// ones again once kTaskButtonIconHiddenFramesTai frames have been drawn since
// the last one was collapsed, and checks the sliding ones.
void EnsureTaskButtonIconRenderingTai() {
  if (g_taskButtonIconRenderingTokenTai) {
    return;
  }
  g_taskButtonIconRenderingTokenTai = Media::CompositionTarget::Rendering(
      [](winrt::Windows::Foundation::IInspectable const&,
         winrt::Windows::Foundation::IInspectable const&) {
        if (g_unloading) {
          return;
        }
        try {
          if (g_taskButtonIconsCollapsedTai &&
              ++g_taskButtonIconFramesTai >= kTaskButtonIconHiddenFramesTai) {
            ShowCollapsedTaskButtonIconsTai();
          }
          if (g_taskButtonIconsSlidingTai > 0) {
            CheckSlidingTaskButtonIconsTai();
          }
          if (!g_taskButtonIconsCollapsedTai &&
              g_taskButtonIconsSlidingTai == 0) {
            RemoveTaskButtonIconRenderingTai();
          }
        } catch (...) {
          HRESULT hr = winrt::to_hresult();
          Wh_Log(L"[IconRefresh] Rendering error %08X", hr);
        }
      });
}
void ScheduleShowingTaskButtonIconsTai() {
  g_taskButtonIconFramesTai = 0;
  g_taskButtonIconsCollapsedTai = true;
  EnsureTaskButtonIconRenderingTai();
}
// For the log: the kind of image, and its size in pixels when it has one.
std::wstring DescribeTaskButtonIconSourceTai(Media::ImageSource const& source) {
  std::wstring description = winrt::get_class_name(source).c_str();
  if (auto bitmap = source.try_as<Media::Imaging::BitmapSource>()) {
    description += L" " + std::to_wstring(bitmap.PixelWidth()) + L"x" +
                   std::to_wstring(bitmap.PixelHeight());
  }
  return description;
}
void ScanTaskButtonIconsTai(TaskButtonIconTrackerTai& tracker,
                            FrameworkElement const& repeater) {
  const uint64_t pass = ++tracker.pass;
  EnumChildElements(repeater, [&tracker, pass](FrameworkElement child) {
    if (winrt::get_class_name(child) != L"Taskbar.TaskListButton") {
      return false;
    }
    // A reused button waits off screen, so only buttons laid out in the row
    // count as seen.
    const auto offset = child.ActualOffset();
    if (child.Visibility() != Visibility::Visible ||
        !(child.ActualWidth() > 0.0) || !std::isfinite(offset.x) ||
        offset.x < -kLayoutToleranceDip) {
      return false;
    }
    auto iconPanel = FindChildByName(child, L"IconPanel");
    auto icon = iconPanel
        ? FindChildByName(iconPanel, L"Icon").try_as<Controls::Image>()
        : nullptr;
    if (!icon) {
      return false;
    }
    void* key = winrt::get_abi(icon);
    auto it = tracker.icons.find(key);
    if (it != tracker.icons.end() && it->second.icon.get() != icon) {
      tracker.icons.erase(it);
      it = tracker.icons.end();
    }
    if (it == tracker.icons.end()) {
      it = tracker.icons.emplace(key, TaskButtonIconStateTai{}).first;
      it->second.icon = winrt::make_weak(icon);
    }
    auto& state = it->second;
    const bool cameBack = state.lastSeenPass + 1 != pass;
    state.lastSeenPass = pass;
    // Shown again by the Rendering handler.
    if (state.collapsed) {
      return false;
    }
    auto source = icon.Source();
    const bool newImage = source != state.source;
    state.source = source;
    if (!source) {
      return false;
    }
    if (icon.Visibility() != Visibility::Visible) {
      RepairHiddenTaskButtonIconTai(&state, icon, iconPanel, child, true);
      return false;
    }
    if (!(cameBack || newImage)) {
      return false;
    }
    state.button = winrt::make_weak(child);
    if (StartWatchingSlidingTaskButtonIconTai(state, icon)) {
      Wh_Log(L"[IconRefresh] %s: %s, left alone while Windows slides it in",
             GetTaskButtonNameTai(child).c_str(),
             newImage ? L"new image" : L"back on screen");
      return false;
    }
    // A plain value is put back afterwards, but setting a bound visibility
    // would drop the binding, so such an icon is left alone.
    auto localVisibility =
        icon.ReadLocalValue(UIElement::VisibilityProperty());
    if (localVisibility.try_as<Data::BindingExpression>()) {
      return false;
    }
    state.localVisibility = localVisibility;
    state.collapsed = true;
    icon.Visibility(Visibility::Collapsed);
    ScheduleShowingTaskButtonIconsTai();
    std::wstring image;
    try {
      image = DescribeTaskButtonIconSourceTai(source);
    } catch (...) {
    }
    Wh_Log(L"[IconRefresh] %s: %s (%s)", GetTaskButtonNameTai(child).c_str(),
           newImage ? L"new image" : L"back on screen", image.c_str());
    return false;
  });
  // Forget buttons that are gone.
  if (pass % 64 == 0) {
    std::erase_if(tracker.icons,
                  [](auto const& entry) { return !entry.second.icon.get(); });
  }
}
void TrackTaskButtonIconsTai(FrameworkElement const& repeater) {
  if (!g_taskButtonIconTrackersTai || !repeater) {
    return;
  }
  auto& trackers = *g_taskButtonIconTrackersTai;
  trackers.remove_if(
      [](auto const& tracker) { return !tracker.repeater.get(); });
  for (auto const& tracker : trackers) {
    if (tracker.repeater.get() == repeater) {
      return;
    }
  }
  // List elements keep their address, and erasing one revokes its handler.
  auto& tracker = trackers.emplace_back();
  tracker.repeater = winrt::make_weak(repeater);
  tracker.layoutUpdatedRevoker = repeater.LayoutUpdated(
      winrt::auto_revoke_t{},
      [trackerPtr = &tracker](
          winrt::Windows::Foundation::IInspectable const&,
          winrt::Windows::Foundation::IInspectable const&) {
        if (g_unloading) {
          return;
        }
        try {
          if (auto repeater = trackerPtr->repeater.get()) {
            CheckTaskbarRowTai(trackerPtr->rowWatch, repeater);
          }
        } catch (...) {
          HRESULT hr = winrt::to_hresult();
          Wh_Log(L"[Row] LayoutUpdated error %08X", hr);
        }
        try {
          if (auto repeater = trackerPtr->repeater.get()) {
            ScanTaskButtonIconsTai(*trackerPtr, repeater);
          }
        } catch (...) {
          HRESULT hr = winrt::to_hresult();
          Wh_Log(L"[IconRefresh] LayoutUpdated error %08X", hr);
        }
      });
  Wh_Log(L"[IconRefresh] watching TaskbarFrameRepeater");
}
// Null for a repeater that TrackTaskButtonIconsTai doesn't watch.
TaskbarRowWatchTai* FindTaskbarRowWatchTai(FrameworkElement const& repeater) {
  if (g_taskButtonIconTrackersTai && repeater) {
    for (auto& tracker : *g_taskButtonIconTrackersTai) {
      if (tracker.repeater.get() == repeater) {
        return &tracker.rowWatch;
      }
    }
  }
  return nullptr;
}
// Gives every hidden icon of the repeater back, also on the buttons it keeps
// off screen for reuse, which the scan doesn't visit.
void RepairAllHiddenTaskButtonIconsTai(FrameworkElement const& repeater) {
  int repaired = 0;
  EnumChildElements(repeater, [&repaired](FrameworkElement child) {
    if (winrt::get_class_name(child) != L"Taskbar.TaskListButton") {
      return false;
    }
    auto iconPanel = FindChildByName(child, L"IconPanel");
    auto icon = iconPanel
        ? FindChildByName(iconPanel, L"Icon").try_as<Controls::Image>()
        : nullptr;
    if (icon && icon.Visibility() != Visibility::Visible &&
        RepairHiddenTaskButtonIconTai(nullptr, icon, iconPanel, child,
                                      false)) {
      repaired++;
    }
    return false;
  });
  if (repaired > 0) {
    Wh_Log(L"[IconRefresh] %d hidden icons given back", repaired);
  }
}
// Removes the handlers and shows any icon still collapsed, so it has to run on
// the taskbar thread.
void RestoreTaskButtonIconsTai() {
  if (!g_taskButtonIconTrackersTai) {
    return;
  }
  for (auto& tracker : *g_taskButtonIconTrackersTai) {
    tracker.layoutUpdatedRevoker.revoke();
  }
  RemoveTaskButtonIconRenderingTai();
  ShowCollapsedTaskButtonIconsTai();
  // Icons overdue are put back in place, ones still sliding in left to Windows.
  CheckSlidingTaskButtonIconsTai();
  g_taskButtonIconsSlidingTai = 0;
  // No icon is to stay hidden once the mod is gone.
  for (auto& tracker : *g_taskButtonIconTrackersTai) {
    try {
      if (auto repeater = tracker.repeater.get()) {
        RepairAllHiddenTaskButtonIconsTai(repeater);
      }
    } catch (...) {
      HRESULT hr = winrt::to_hresult();
      Wh_Log(L"[IconRefresh] repair error %08X", hr);
    }
  }
  g_taskButtonIconTrackersTai.reset();
}
struct ChildLayoutObservationTai {
  FrameworkElement element{nullptr};
  winrt::hstring className;
  winrt::Windows::Foundation::Rect rect{};
  winrt::Windows::Foundation::Rect rootRect{};
  std::wstring automationName;
  bool hasValidRect{false};
  bool hasValidRootRect{false};
  bool isStartButton{false};
  bool isParked{false};
};
struct ChildrenLayoutMeasurementTai {
  std::vector<ChildLayoutObservationTai> children;
  double capturedContentWidth{0.0};
  double totalWidth{0.0};
  double leftMostEdge{0.0};
  double rightMostEdge{0.0};
  int validChildrenCount{0};
  int visualChildCount{0};
  int parkedChildCount{0};
};
ChildrenLayoutMeasurementTai CaptureChildrenLayoutTai(
    FrameworkElement const& element) {
  ChildrenLayoutMeasurementTai measurement;
  if (!element) {
    return measurement;
  }
  int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
  measurement.visualChildCount = childrenCount;
  measurement.children.reserve(static_cast<size_t>(std::max(0, childrenCount)));
  for (int i = 0; i < childrenCount; i++) {
    ChildLayoutObservationTai observation;
    observation.element =
        Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
    if (!observation.element) {
      Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
      continue;
    }
    observation.className = winrt::get_class_name(observation.element);
    // Fork addition: see GetTrayItemFrameTai. The tray's item is not a task
    // button. Leaving it out keeps the task width, the virtual surface and the
    // button styling as they were when the tray was outside the repeater.
    if (GetTrayItemFrameTai(observation.element, observation.className)) {
      measurement.visualChildCount--;
      continue;
    }
    observation.isStartButton =
        IsStartButtonElement(observation.element, observation.className);
    // Fork addition: the repeater keeps the buttons of closed windows as
    // children to reuse them, parked off screen (see ScanTaskButtonIconsTai).
    // They aren't in the row, so they don't count towards the virtual surface.
    // Counted, they kept the surface as wide as the most buttons ever open, so
    // after 50 windows had been opened and closed it stayed 2500 wider than
    // the row until Explorer restarted, and flyouts that Windows places from
    // the buttons' layout positions, such as Task View's desktop previews,
    // opened far from their buttons. They stay in children, which the styling
    // and the row measurement go through and judge by position themselves.
    const auto offset = observation.element.ActualOffset();
    if (std::isfinite(offset.x) && offset.x < -kLayoutToleranceDip) {
      observation.isParked = true;
      measurement.visualChildCount--;
      measurement.parkedChildCount++;
    } else if (observation.className != L"Taskbar.AugmentedEntryPointButton") {
      const double actualWidth = observation.element.ActualWidth();
      if (std::isfinite(actualWidth) && actualWidth > 0.0) {
        measurement.capturedContentWidth += actualWidth;
      }
    }
    if (observation.className == L"Taskbar.TaskListButton") {
      try {
        auto value = observation.element.GetValue(
            Automation::AutomationProperties::NameProperty());
        observation.automationName =
            winrt::unbox_value_or<winrt::hstring>(value, L"").c_str();
      } catch (...) {
        observation.automationName.clear();
      }
    }
    measurement.children.push_back(std::move(observation));
  }
  return measurement;
}
bool IsValidChildLayoutRectTai(
    winrt::Windows::Foundation::Rect const& rect) {
  return rect.Width > 0.0 &&
         rect.Height > 0.0 &&
         std::isfinite(rect.X) &&
         std::isfinite(rect.Y) &&
         std::isfinite(rect.Width) &&
         std::isfinite(rect.Height) &&
         rect.X >= -kLayoutToleranceDip &&
         rect.Y >= -kLayoutToleranceDip;
}
void RefreshChildrenLayoutMeasurementTai(
    FrameworkElement const& boundsRelativeTo,
    FrameworkElement const& rootBoundsRelativeTo,
    ChildrenLayoutMeasurementTai* measurement) {
  if (!boundsRelativeTo || !measurement) {
    return;
  }
  measurement->totalWidth = 0.0;
  measurement->leftMostEdge = 0.0;
  measurement->rightMostEdge = 0.0;
  measurement->validChildrenCount = 0;
  double minEdge = std::numeric_limits<double>::infinity();
  double maxEdge = -std::numeric_limits<double>::infinity();
  for (auto& observation : measurement->children) {
    observation.hasValidRect = false;
    observation.hasValidRootRect = false;
    // Fork addition: a button just parked can still have its place in the row
    // here, by its transform, and then counted towards the row's width but not
    // towards the virtual surface's. That left the background and the tray
    // behind for a moment when two apps were closed right after each other.
    if (observation.isParked) {
      continue;
    }
    try {
      auto transform =
          observation.element.TransformToVisual(boundsRelativeTo);
      observation.rect = transform.TransformBounds(
          winrt::Windows::Foundation::Rect(
              0,
              0,
              observation.element.ActualWidth(),
              observation.element.ActualHeight()));
      observation.hasValidRect = IsValidChildLayoutRectTai(observation.rect);
    } catch (...) {
      observation.hasValidRect = false;
    }
    if (rootBoundsRelativeTo) {
      try {
        auto transform =
            observation.element.TransformToVisual(rootBoundsRelativeTo);
        observation.rootRect = transform.TransformBounds(
            winrt::Windows::Foundation::Rect(
                0,
                0,
                observation.element.ActualWidth(),
                observation.element.ActualHeight()));
        observation.hasValidRootRect =
            IsValidChildLayoutRectTai(observation.rootRect);
      } catch (...) {
        observation.hasValidRootRect = false;
      }
    }
    if (observation.hasValidRect &&
        observation.className != L"Taskbar.AugmentedEntryPointButton") {
      measurement->totalWidth += observation.rect.Width;
      minEdge = std::min(minEdge, static_cast<double>(observation.rect.X));
      maxEdge = std::max(
          maxEdge,
          static_cast<double>(observation.rect.X + observation.rect.Width));
      measurement->validChildrenCount++;
    }
  }
  if (measurement->validChildrenCount > 0 &&
      minEdge != std::numeric_limits<double>::infinity()) {
    measurement->leftMostEdge = minEdge;
    measurement->rightMostEdge = maxEdge;
  }
}
ChildrenLayoutMeasurementTai MeasureValidChildren(
    FrameworkElement const& element,
    FrameworkElement const& boundsRelativeTo = nullptr) {
  auto measurement = CaptureChildrenLayoutTai(element);
  RefreshChildrenLayoutMeasurementTai(
      boundsRelativeTo ? boundsRelativeTo : element,
      nullptr,
      &measurement);
  return measurement;
}
FrameworkElement FindCapturedChildByClassNameTai(
    ChildrenLayoutMeasurementTai const& measurement,
    PCWSTR className) {
  for (const auto& observation : measurement.children) {
    if (observation.className == className) {
      return observation.element;
    }
  }
  return nullptr;
}
const ChildLayoutObservationTai* FindCapturedStartButtonTai(
    ChildrenLayoutMeasurementTai const& measurement) {
  for (const auto& observation : measurement.children) {
    if (observation.isStartButton) {
      return &observation;
    }
  }
  return nullptr;
}
uint64_t AppendChildStyleSignatureTai(
    uint64_t signature,
    std::wstring_view value) {
  constexpr uint64_t kFnvPrime = 1099511628211ULL;
  for (wchar_t ch : value) {
    signature ^= static_cast<uint64_t>(ch);
    signature *= kFnvPrime;
  }
  return signature;
}
uint64_t GetChildStyleSignatureTai(
    ChildrenLayoutMeasurementTai const& measurement) {
  constexpr uint64_t kFnvOffsetBasis = 14695981039346656037ULL;
  constexpr uint64_t kFnvPrime = 1099511628211ULL;
  uint64_t signature = kFnvOffsetBasis;
  for (const auto& child : measurement.children) {
    signature ^= static_cast<uint64_t>(
        reinterpret_cast<uintptr_t>(winrt::get_abi(child.element)));
    signature *= kFnvPrime;
    signature = AppendChildStyleSignatureTai(
        signature,
        std::wstring_view(child.className.c_str(), child.className.size()));
    signature = AppendChildStyleSignatureTai(signature, child.automationName);
    signature ^= child.hasValidRect ? 1ULL : 0ULL;
    signature *= kFnvPrime;
    // Fork addition: a new taskbar height restyles the buttons from this pass,
    // before they are laid out at that height, so restyle them once they are.
    // See UpdateTaskButtonIndicatorsTai.
    if (child.className == L"Taskbar.TaskListButton") {
      signature ^= static_cast<uint64_t>(
          std::llround(child.element.ActualHeight() * 8.0));
      signature *= kFnvPrime;
    }
  }
  signature ^= static_cast<uint64_t>(measurement.children.size());
  signature *= kFnvPrime;
  return signature;
}
bool ApplyTaskbarButtonSizing(
    ChildrenLayoutMeasurementTai const& measurement) {
  bool layoutChanged = false;
  for (const auto& child : measurement.children) {
    layoutChanged =
        ApplyTaskbarButtonSizeToElement(child.element, child.className) ||
        layoutChanged;
  }
  return layoutChanged;
}
// Fork addition. Windows bottom-aligns a task button's running indicator in
// the icon panel, a fixed margin up from its bottom, and centers the icon in
// the same panel. A bigger icon or a shorter taskbar therefore brings the
// icon's bottom edge down past the indicator's top edge, and as the icon is
// drawn after the indicator, the indicator disappears behind it -- entirely,
// for the short one an app in the background gets. Where they overlap, move
// the indicator down to a small gap under the icon, keeping it inside the
// button's highlight. If that leaves too little room, make it thinner, down to
// a minimum. If even that does not fit (an icon about as tall as the
// highlight), put it at the bottom of the highlight and draw it over the icon,
// so a running app never loses its indicator. Where they do not overlap,
// Windows' placement is kept. Everything is read from the laid-out panel, in
// DIPs, so this follows the taskbar height, icon size and button size settings
// at any display scale. The progress bar takes the running indicator's place
// and gets the same move, but keeps its own height and drawing order.
constexpr double kRunningIndicatorHeightTai = 3.5;
constexpr double kRunningIndicatorMinHeightTai = 2.0;
constexpr double kProgressIndicatorHeightTai = 3.8;
constexpr double kIndicatorIconGapTai = 1.0;
constexpr double kIndicatorHighlightInsetTai = 0.5;
// The indicators' margins as the template sets them. Margin() returns that only
// while the element has no local margin, so it is kept from before one is set.
thread_local std::optional<Thickness> g_runningIndicatorTemplateMarginTai;
thread_local std::optional<Thickness> g_progressIndicatorTemplateMarginTai;
struct IndicatorRoomTai {
  double panelHeight;
  double iconBottom;
  double highlightBottom;
};
bool HasLocalValueTai(DependencyObject const& element,
                      DependencyProperty const& property) {
  return element.ReadLocalValue(property) != DependencyProperty::UnsetValue();
}
Thickness GetIndicatorTemplateMarginTai(FrameworkElement const& indicator,
                                        std::optional<Thickness>* cache) {
  if (!HasLocalValueTai(indicator, FrameworkElement::MarginProperty())) {
    *cache = indicator.Margin();
  } else if (!*cache) {
    indicator.ClearValue(FrameworkElement::MarginProperty());
    *cache = indicator.Margin();
  }
  return **cache;
}
void PlaceIndicatorBelowIconTai(FrameworkElement const& indicator,
                                bool isRunningIndicator,
                                IndicatorRoomTai const& room) {
  if (indicator.VerticalAlignment() != VerticalAlignment::Bottom) {
    return;  // Moved by another mod.
  }
  const Thickness templateMargin = GetIndicatorTemplateMarginTai(
      indicator,
      isRunningIndicator ? &g_runningIndicatorTemplateMarginTai
                         : &g_progressIndicatorTemplateMarginTai);
  double height = isRunningIndicator
                      ? kRunningIndicatorHeightTai
                      : std::max(indicator.ActualHeight(),
                                 kProgressIndicatorHeightTai);
  const double templateBottom = room.panelHeight - templateMargin.Bottom;
  const double top = room.iconBottom + kIndicatorIconGapTai;
  std::optional<double> bottom;  // Unset: Windows' placement clears the icon.
  bool drawOverIcon = false;
  if (templateBottom - height < top) {
    const double maxBottom = std::max(
        room.highlightBottom - kIndicatorHighlightInsetTai, templateBottom);
    if (top + height <= maxBottom) {
      bottom = top + height;
    } else {
      bottom = maxBottom;
      if (isRunningIndicator) {
        height = std::max(maxBottom - top, kRunningIndicatorMinHeightTai);
        drawOverIcon = maxBottom - height < room.iconBottom;
      }
    }
  }
  bool changed = false;
  const bool hasLocalMargin =
      HasLocalValueTai(indicator, FrameworkElement::MarginProperty());
  if (bottom) {
    Thickness margin = templateMargin;
    margin.Bottom = room.panelHeight - *bottom;
    if (!hasLocalMargin ||
        std::abs(indicator.Margin().Bottom - margin.Bottom) > 0.01) {
      indicator.Margin(margin);
      changed = true;
    }
  } else if (hasLocalMargin) {
    indicator.ClearValue(FrameworkElement::MarginProperty());
    changed = true;
  }
  if (isRunningIndicator && !(std::abs(indicator.Height() - height) <= 0.01)) {
    indicator.Height(height);
    changed = true;
  }
  if (drawOverIcon !=
      HasLocalValueTai(indicator, Controls::Canvas::ZIndexProperty())) {
    if (drawOverIcon) {
      Controls::Canvas::SetZIndex(indicator, 1);
    } else {
      indicator.ClearValue(Controls::Canvas::ZIndexProperty());
    }
    changed = true;
  }
  if (changed) {
    Wh_Log(L"%s: panel %.2f, icon bottom %.2f, highlight bottom %.2f, "
           L"template bottom %.2f -> bottom %.2f, height %.2f%s",
           isRunningIndicator ? L"RunningIndicator" : L"ProgressIndicator",
           room.panelHeight, room.iconBottom, room.highlightBottom,
           templateBottom, bottom.value_or(templateBottom), height,
           drawOverIcon ? L", over the icon" : L"");
  }
}
void UpdateTaskButtonIndicatorsTai(FrameworkElement const& iconPanel) {
  auto runningIndicator = FindChildByName(iconPanel, L"RunningIndicator");
  auto progressIndicator = FindChildByName(iconPanel, L"ProgressIndicator");
  if (!runningIndicator && !progressIndicator) {
    return;
  }
  if (g_unloading) {
    for (auto const& indicator : {runningIndicator, progressIndicator}) {
      if (indicator) {
        indicator.ClearValue(FrameworkElement::MarginProperty());
        indicator.ClearValue(Controls::Canvas::ZIndexProperty());
      }
    }
    if (runningIndicator) {
      runningIndicator.ClearValue(FrameworkElement::HeightProperty());
    }
    return;
  }
  auto icon = FindChildByName(iconPanel, L"Icon");
  const double panelHeight = iconPanel.ActualHeight();
  if (!icon || !(panelHeight > 0.0)) {
    return;
  }
  // The icon may have just been given a new size, which layout has not applied
  // yet. It stays centered, so take its center from layout and its size from
  // what was set.
  double iconSize = icon.Height();
  if (!(iconSize > 0.0)) {
    iconSize = icon.ActualHeight();
  }
  IndicatorRoomTai room{
      panelHeight,
      icon.ActualOffset().y + (icon.ActualHeight() + iconSize) / 2.0,
      panelHeight,
  };
  if (auto highlight = FindChildByName(iconPanel, L"BackgroundElement")) {
    const double highlightHeight = highlight.ActualHeight();
    if (highlightHeight > 0.0) {
      room.highlightBottom = std::min(
          panelHeight, highlight.ActualOffset().y + highlightHeight);
    }
  }
  if (runningIndicator) {
    PlaceIndicatorBelowIconTai(runningIndicator, true, room);
  }
  if (progressIndicator) {
    PlaceIndicatorBelowIconTai(progressIndicator, false, room);
  }
}
void ApplyMeasuredChildStyles(
    ChildrenLayoutMeasurementTai const& measurement) {
  const float tbHeightFloat = static_cast<float>(g_settings.userDefinedTaskbarHeight);
  auto userDefinedTaskButtonCornerRadius = std::to_wstring(g_settings.userDefinedTaskButtonCornerRadius);
  for (const auto& observation : measurement.children) {
    if (!observation.hasValidRect) {
      continue;
    }
    auto const& child = observation.element;
    auto const& className = observation.className;
    SetElementPropertyFromString(
        child,
        className.c_str(),
        L"CornerRadius",
        userDefinedTaskButtonCornerRadius);
    if (className == L"Taskbar.SearchBoxButton") {
      // Search only needs the common sizing helper above.
    } else if (className == L"Taskbar.TaskListButton") {
      auto innerElementChild = FindChildByClassName(child, L"Taskbar.TaskListLabeledButtonPanel");
      if (innerElementChild) {
        auto iconElementChild = FindChildByName(innerElementChild, L"Icon");
        if (iconElementChild) {
          iconElementChild.Width(g_settings.userDefinedTaskbarIconSize);
          iconElementChild.Height(g_settings.userDefinedTaskbarIconSize);
          SetDividerForElement(child, tbHeightFloat, false);
          if (!observation.automationName.empty()) {
            for (const auto& pattern :
                 g_settings.compiledDividedAppPatterns) {
              if (MatchesDividedAppPatternTai(
                      observation.automationName,
                      pattern)) {
                SetDividerForElement(child, tbHeightFloat, true);
                break;
              }
            }
          }
        }
      }
    } else if (className == L"Taskbar.AugmentedEntryPointButton") {  // widget element
      child.Margin(Thickness{0, 0, 0, 0});
      auto ExperienceToggleButtonRootPanelElement = FindChildByName(child, L"ExperienceToggleButtonRootPanel");
      if (ExperienceToggleButtonRootPanelElement) {
        ExperienceToggleButtonRootPanelElement.Margin(Thickness{0, 0, 0, 0});
      }
      continue;
    } else if (className == L"Taskbar.OverflowToggleButton") {  // overflow button
      if (auto OverflowToggleButtonRootPanel = FindChildByName(child, L"OverflowToggleButtonRootPanel")) {
        if (auto RightOverflowButtonDivider = FindChildByName(OverflowToggleButtonRootPanel, L"RightOverflowButtonDivider")) {
          if (g_settings.userDefinedTrayAreaDivider) {
            RightOverflowButtonDivider.Opacity(0);
          } else {
            StyleNativeDividerElement(RightOverflowButtonDivider);
          }
        }
      }
    }
    if (auto iconPanelElement = FindChildByName(child, L"IconPanel")) {
      if (auto mostRecentlyUsedDivider = FindChildByName(iconPanelElement, L"MostRecentlyUsedDivider")) {
        StyleNativeDividerElement(mostRecentlyUsedDivider);
      }
      if (auto progressIndicator = FindChildByName(iconPanelElement, L"ProgressIndicator")) {
        if (auto layoutRoot = FindChildByName(progressIndicator, L"LayoutRoot")) {
          if (auto progressBarRoot = FindChildByName(layoutRoot, L"ProgressBarRoot")) {
            if (auto border = FindChildByClassName(progressBarRoot, L"Windows.UI.Xaml.Controls.Border")) {
              if (auto grid = FindChildByClassName(border, L"Windows.UI.Xaml.Controls.Grid")) {
                grid.Height(kProgressIndicatorHeightTai);
                if (auto progressBarTrack = FindChildByName(grid, L"ProgressBarTrack")) {
                  progressBarTrack.Opacity(0.5);
                }
              }
            }
          }
        }
      } else if (auto runningIndicator = FindChildByName(iconPanelElement, L"RunningIndicator")) {
        runningIndicator.Opacity(1);
      }
      // Fork addition: this also sets the running indicator's height.
      UpdateTaskButtonIndicatorsTai(iconPanelElement);
    }
  }
}
void ApplyChildStylesIfRequired(
    FrameworkElement const& container,
    FrameworkElement const& rootBoundsRelativeTo,
    ChildrenLayoutMeasurementTai* measurement,
    TaskbarChildStyleCache* cache,
    uint64_t styleGeneration) {
  if (!container || !measurement || !cache) {
    return;
  }
  uint64_t signature = GetChildStyleSignatureTai(*measurement);
  if (cache->valid &&
      cache->generation == styleGeneration &&
      cache->signature == signature) {
    return;
  }
  if (ApplyTaskbarButtonSizing(*measurement)) {
    container.UpdateLayout();
    *measurement = CaptureChildrenLayoutTai(container);
    RefreshChildrenLayoutMeasurementTai(
        container,
        rootBoundsRelativeTo,
        measurement);
    signature = GetChildStyleSignatureTai(*measurement);
  }
  ApplyMeasuredChildStyles(*measurement);
  cache->generation = styleGeneration;
  cache->signature = signature;
  cache->valid = true;
}
void DisableElementClip(FrameworkElement const& element) {
  if (!element) {
    return;
  }
  try {
    element.Clip(nullptr);
  } catch (...) {
  }
}
void DisableClipForAncestorChain(FrameworkElement element, int maxDepth = 8) {
  for (int i = 0; element && i < maxDepth; ++i) {
    DisableElementClip(element);
    try {
      element = Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    } catch (...) {
      break;
    }
  }
}
bool SetVirtualLayoutWidth(FrameworkElement const& element, double width) {
  if (!element || !std::isfinite(width) || width <= 0.0) {
    return false;
  }
  bool changed = false;
  try {
    if (!IsExpectedTaskbarButtonDimension(element.Width(), width)) {
      element.Width(width);
      changed = true;
    }
    if (!IsExpectedTaskbarButtonDimension(element.MinWidth(), width)) {
      element.MinWidth(width);
      changed = true;
    }
    if (!IsExpectedTaskbarButtonDimension(element.MaxWidth(), width)) {
      element.MaxWidth(width);
      changed = true;
    }
    element.HorizontalAlignment(HorizontalAlignment::Left);
    DisableElementClip(element);
    if (changed) {
      element.InvalidateMeasure();
      element.InvalidateArrange();
    }
  } catch (...) {
  }
  return changed;
}
// Fork addition: the island's background is BackgroundFill clipped to the
// island's rounded rectangle (see CreateTaskbarBackgroundCompositionResourcesTai),
// and BackgroundFill paints only its own layout box, the virtual layout
// surface. The island's right end can lie past that surface: with a large
// TaskbarWidth and the buttons at the bar's left edge, the bar reaches up to
// half a screen right of the buttons' slot (by the layout's arithmetic a
// full-width background with very few buttons can too, by less). That part
// of the bar had no fill, so it looked see-through, while the border, a
// separate visual, was still drawn. A negative right margin lets the fill run
// `rightBleed` further without changing the width its parents measure, so
// nothing else moves; the clip still limits it to the island.
bool SetBackgroundFillLayoutWidthTai(FrameworkElement const& backgroundFill,
                                     double layoutWidth,
                                     double rightBleed) {
  if (!backgroundFill || !std::isfinite(rightBleed) || rightBleed < 0.0) {
    return false;
  }
  bool changed = SetVirtualLayoutWidth(backgroundFill, layoutWidth + rightBleed);
  try {
    const bool hasLocalMargin =
        HasLocalValueTai(backgroundFill, FrameworkElement::MarginProperty());
    if (rightBleed > 0.0) {
      Thickness margin = backgroundFill.Margin();
      if (!hasLocalMargin || std::abs(margin.Right + rightBleed) > 0.01) {
        margin.Right = -rightBleed;
        backgroundFill.Margin(margin);
        changed = true;
      }
    } else if (hasLocalMargin) {
      backgroundFill.ClearValue(FrameworkElement::MarginProperty());
      changed = true;
    }
    if (changed) {
      backgroundFill.InvalidateMeasure();
      backgroundFill.InvalidateArrange();
    }
  } catch (...) {
  }
  return changed;
}
double CalculateDynamicTaskbarVirtualSurfaceWidth(int visualChildCount,
                                                  double capturedContentWidth,
                                                  double rootWidth,
                                                  double rasterizationScale,
                                                  double trayItemWidth) {
  if (g_unloading ||
      !std::isfinite(rootWidth) ||
      rootWidth <= 0.0 ||
      !std::isfinite(rasterizationScale) ||
      rasterizationScale <= 0.0) {
    return rootWidth;
  }
  const double buttonSize = std::max<double>(
      1.0, static_cast<double>(g_settings.userDefinedTaskbarButtonSize));
  const double childCountEstimate =
      static_cast<double>(std::max(visualChildCount, 1)) * buttonSize;
  const double measuredContentWidth =
      std::isfinite(capturedContentWidth) && capturedContentWidth > 0.0
          ? capturedContentWidth
          : 0.0;
  const double requiredContentWidth =
      std::max(measuredContentWidth, childCountEstimate);
  // Keep one monitor width free so ItemsRepeater can realize newly added or
  // previously overflowed buttons on subsequent layout passes.
  double freeWidth = rootWidth;
  // Fork addition: with the newer layout the tray is an item at the right end
  // of the repeater (see GetTrayItemFrameTai), while the buttons stay centered
  // on its full width, so half the free width has to fit the tray and a button
  // or the buttons would be pushed off center. Only adds width when the tray
  // is that wide, e.g. a narrow portrait monitor, so the buttons' layout
  // doesn't move each time the tray's width changes.
  if (std::isfinite(trayItemWidth) && trayItemWidth > 0.0) {
    freeWidth = std::max(freeWidth, 2.0 * (trayItemWidth + buttonSize));
  }
  const double requestedVirtualWidth = requiredContentWidth + freeWidth;
  // Packed HSHELL_GETMINRECT coordinates use signed 16-bit components. Limit
  // the virtual surface to half that physical span so centering and scaling
  // retain coordinate headroom on either side of the island.
  const double coordinateSafeWidth =
      kTaskbarVirtualSurfaceMaxPhysicalWidth / rasterizationScale;
  const double maximumVirtualWidth =
      std::max(rootWidth, coordinateSafeWidth);
  const double virtualWidth =
      std::clamp(requestedVirtualWidth, rootWidth, maximumVirtualWidth);
  return std::isfinite(virtualWidth) && virtualWidth > rootWidth
      ? virtualWidth
      : rootWidth;
}
void ApplyVirtualTaskbarLayoutSurface(FrameworkElement const& xamlRootContent,
                                      FrameworkElement const& taskFrame,
                                      FrameworkElement const& rootGridTaskBar,
                                      FrameworkElement const& taskbarFrameRepeater,
                                      FrameworkElement const& taskbarBackground,
                                      FrameworkElement const& backgroundFillParent,
                                      FrameworkElement const& backgroundFillChild,
                                      double virtualWidth) {
  if (!std::isfinite(virtualWidth) || virtualWidth <= 0.0) {
    return;
  }
  // Keep the physical taskbar frame at the monitor width. Only the taskbar
  // content surface is virtualized. This gives ItemsRepeater more measure space
  // without making the whole taskbar window logically wider.
  DisableElementClip(xamlRootContent);
  DisableElementClip(taskFrame);
  DisableClipForAncestorChain(rootGridTaskBar);
  SetVirtualLayoutWidth(rootGridTaskBar, virtualWidth);
  SetVirtualLayoutWidth(taskbarFrameRepeater, virtualWidth);
  SetVirtualLayoutWidth(taskbarBackground, virtualWidth);
  SetVirtualLayoutWidth(backgroundFillParent, virtualWidth);
  // One screen width of bleed covers every island position; see
  // SetBackgroundFillLayoutWidthTai. None when unloading, so the stock
  // taskbar gets its margin back.
  SetBackgroundFillLayoutWidthTai(
      backgroundFillChild, virtualWidth,
      g_unloading ? 0.0 : std::max(0.0, xamlRootContent.ActualWidth()));
}
void SetTaskbarOverflowButtonSuppressed(FrameworkElement const& overflowButton,
                                        bool suppress,
                                        TaskbarState* state) {
  if (!state) {
    return;
  }
  if (!overflowButton) {
    state->lastOverflowButtonIdentity = 0;
    state->overflowButtonSuppressionKnown = false;
    return;
  }
  try {
    const uintptr_t overflowButtonIdentity =
        reinterpret_cast<uintptr_t>(winrt::get_abi(overflowButton));
    const bool suppressionTransition =
        !state->overflowButtonSuppressionKnown ||
        state->lastOverflowButtonIdentity != overflowButtonIdentity ||
        state->overflowButtonSuppressed != suppress;
    if (suppress) {
      overflowButton.Opacity(0.0);
      overflowButton.IsHitTestVisible(false);
      overflowButton.MinWidth(0.0);
      overflowButton.MaxWidth(0.0);
      overflowButton.Width(0.0);
      overflowButton.Clip(nullptr);
      if (suppressionTransition) {
        overflowButton.InvalidateMeasure();
        overflowButton.InvalidateArrange();
        overflowButton.UpdateLayout();
      }
    } else {
      overflowButton.Opacity(1.0);
      overflowButton.IsHitTestVisible(true);
      overflowButton.ClearValue(FrameworkElement::WidthProperty());
      overflowButton.ClearValue(FrameworkElement::MinWidthProperty());
      overflowButton.ClearValue(FrameworkElement::MaxWidthProperty());
    }
    state->lastOverflowButtonIdentity = overflowButtonIdentity;
    state->overflowButtonSuppressionKnown = true;
    state->overflowButtonSuppressed = suppress;
  } catch (...) {
  }
}
// ---- Temporary taskbar geometry diagnostics -------------------------------
// Set to false after collecting logs. The throttle keeps ApplyStyle from
// flooding Windhawk logs during insertion/removal animations.
constexpr bool kDebugTaskbarGeometry = true;
constexpr int64_t kDebugTaskbarGeometryMinIntervalMs = 250;
std::atomic<int64_t> g_lastTaskbarGeometryDebugLogMs = 0;
bool ShouldLogTaskbarGeometry(bool interesting) {
  if constexpr (!kDebugTaskbarGeometry) {
    return false;
  }
  if (!interesting) {
    return false;
  }
  const int64_t nowMs = DelayedApplyNowMs();
  int64_t lastMs = g_lastTaskbarGeometryDebugLogMs.load();
  while (nowMs - lastMs >= kDebugTaskbarGeometryMinIntervalMs) {
    if (g_lastTaskbarGeometryDebugLogMs.compare_exchange_weak(lastMs, nowMs)) {
      return true;
    }
  }
  return false;
}
bool TryGetDebugBoundsRelativeTo(FrameworkElement const& element,
                                 winrt::Windows::UI::Xaml::UIElement const& relativeTo,
                                 winrt::Windows::Foundation::Rect& rect) {
  if (!element) {
    return false;
  }
  try {
    auto transform = element.TransformToVisual(relativeTo);
    rect = transform.TransformBounds(
        winrt::Windows::Foundation::Rect(0, 0, element.ActualWidth(), element.ActualHeight()));
    return std::isfinite(rect.X) &&
           std::isfinite(rect.Y) &&
           std::isfinite(rect.Width) &&
           std::isfinite(rect.Height);
  } catch (...) {
    return false;
  }
}
static bool BuildMeasuredMinimizeAnimationButtonsTai(
    ChildrenLayoutMeasurementTai const& taskbarChildrenMeasurement,
    const RECT& monitorRect,
    double targetTaskRootOffsetXDip,
    double targetTaskbarIslandScale,
    double targetScaleCenterScreenXDip,
    double rasterizationScale,
    std::vector<MinimizeAnimationMeasuredButtonTai>* measuredButtons) {
  if (!measuredButtons ||
      IsRectEmpty(&monitorRect) ||
      !std::isfinite(targetTaskRootOffsetXDip) ||
      !std::isfinite(targetTaskbarIslandScale) ||
      !std::isfinite(targetScaleCenterScreenXDip) ||
      !std::isfinite(rasterizationScale) ||
      rasterizationScale <= 0.0) {
    return false;
  }
  measuredButtons->clear();
  measuredButtons->reserve(taskbarChildrenMeasurement.children.size());
  for (const auto& observation : taskbarChildrenMeasurement.children) {
    if (observation.className != L"Taskbar.TaskListButton" ||
        !observation.hasValidRootRect) {
      continue;
    }
    auto const& layoutRect = observation.rootRect;
    const double unscaledLeftDip = layoutRect.X + targetTaskRootOffsetXDip;
    const double unscaledRightDip = layoutRect.X + layoutRect.Width + targetTaskRootOffsetXDip;
    const double visibleLeftDip = ApplyScaleToScreenX(
        static_cast<float>(unscaledLeftDip),
        static_cast<float>(targetScaleCenterScreenXDip),
        static_cast<float>(targetTaskbarIslandScale));
    const double visibleRightDip = ApplyScaleToScreenX(
        static_cast<float>(unscaledRightDip),
        static_cast<float>(targetScaleCenterScreenXDip),
        static_cast<float>(targetTaskbarIslandScale));
    if (!std::isfinite(visibleLeftDip) || !std::isfinite(visibleRightDip)) {
      continue;
    }
    RECT visibleRectPx{};
    visibleRectPx.left = monitorRect.left + static_cast<LONG>(std::lround(std::min(visibleLeftDip, visibleRightDip) * rasterizationScale));
    visibleRectPx.right = monitorRect.left + static_cast<LONG>(std::lround(std::max(visibleLeftDip, visibleRightDip) * rasterizationScale));
    // Preserve only the measured X interval. The shell min-rect already carries
    // the correct bottom-taskbar Y coordinates; root-relative XAML Y values are
    // not in the same coordinate space on every monitor/taskbar edge.
    visibleRectPx.top = 1;
    visibleRectPx.bottom = 2;
    if (!IsUsableMeasuredButtonRectTai(visibleRectPx)) {
      continue;
    }
    measuredButtons->push_back(MinimizeAnimationMeasuredButtonTai{
        visibleRectPx,
        TrimTai(observation.automationName)});
  }
  return !measuredButtons->empty();
}
static void UpdateMinimizeAnimationCorrectionForMonitorTai(
    const std::wstring& monitorName,
    ChildrenLayoutMeasurementTai const& taskbarChildrenMeasurement,
    bool useVirtualTaskbarSurface,
    double targetTaskRootOffsetXDip,
    double targetTaskbarIslandScale,
    double targetScaleCenterScreenXDip,
    double rasterizationScale,
    double scaledBackgroundLeftScreenDip,
    double scaledBackgroundRightScreenDip) {
  if (g_unloading ||
      (!useVirtualTaskbarSurface &&
       targetTaskbarIslandScale >= static_cast<double>(0.999f))) {
    ClearMinimizeAnimationCorrectionForMonitorTai(monitorName);
    return;
  }
  RECT monitorRect{};
  RECT taskbarClampRect{};
  const bool haveMonitorRect = GetMonitorRectByNameTai(monitorName, &monitorRect);
  if (haveMonitorRect) {
    taskbarClampRect.left = monitorRect.left +
        static_cast<LONG>(std::lround(scaledBackgroundLeftScreenDip * rasterizationScale));
    taskbarClampRect.right = monitorRect.left +
        static_cast<LONG>(std::lround(scaledBackgroundRightScreenDip * rasterizationScale));
    taskbarClampRect.top = monitorRect.top;
    taskbarClampRect.bottom = monitorRect.bottom;
    if (taskbarClampRect.right <= taskbarClampRect.left) {
      taskbarClampRect = monitorRect;
    }
  }
  std::vector<MinimizeAnimationMeasuredButtonTai> measuredButtons;
  if (haveMonitorRect) {
    BuildMeasuredMinimizeAnimationButtonsTai(
        taskbarChildrenMeasurement,
        monitorRect,
        targetTaskRootOffsetXDip,
        targetTaskbarIslandScale,
        targetScaleCenterScreenXDip,
        rasterizationScale,
        &measuredButtons);
  }
  // The transform remains the fallback for shell payloads that can't be
  // matched to a freshly measured taskbar button.
  SetMinimizeAnimationCorrectionForMonitorTai(
      monitorName,
      monitorRect,
      targetTaskRootOffsetXDip,
      targetTaskbarIslandScale,
      targetScaleCenterScreenXDip,
      rasterizationScale,
      haveMonitorRect ? &taskbarClampRect : nullptr,
      std::move(measuredButtons));
}
void LogDebugRect(PCWSTR label, bool ok, winrt::Windows::Foundation::Rect const& rect) {
  if (!ok) {
    Wh_Log(L"    %-18s unavailable", label);
    return;
  }
  Wh_Log(L"    %-18s X=%8.2f Y=%8.2f W=%8.2f H=%8.2f R=%8.2f B=%8.2f",
         label,
         rect.X,
         rect.Y,
         rect.Width,
         rect.Height,
         rect.X + rect.Width,
         rect.Y + rect.Height);
}
void LogElementGeometry(PCWSTR tag,
                        FrameworkElement const& element,
                        FrameworkElement const& rootGridTaskBar,
                        FrameworkElement const& taskbarFrameRepeater,
                        FrameworkElement const& taskFrame) {
  if (!element) {
    Wh_Log(L"[TBGEOM] %s: <null>", tag);
    return;
  }
  std::wstring className;
  std::wstring name;
  std::wstring automationId;
  try { className = std::wstring(winrt::get_class_name(element).c_str()); } catch (...) { className = L"<class?>"; }
  try { name = std::wstring(element.Name().c_str()); } catch (...) { name = L""; }
  try { automationId = std::wstring(Automation::AutomationProperties::GetAutomationId(element).c_str()); } catch (...) { automationId = L""; }
  auto parent = Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
  std::wstring parentClass;
  std::wstring parentName;
  if (parent) {
    try { parentClass = std::wstring(winrt::get_class_name(parent).c_str()); } catch (...) { parentClass = L"<class?>"; }
    try { parentName = std::wstring(parent.Name().c_str()); } catch (...) { parentName = L""; }
  } else {
    parentClass = L"<null>";
  }
  Thickness margin{};
  winrt::Windows::Foundation::Numerics::float3 actualOffset{};
  try { margin = element.Margin(); } catch (...) {}
  try { actualOffset = element.ActualOffset(); } catch (...) {}
  winrt::Windows::Foundation::Numerics::float3 visualOffset{};
  winrt::Windows::Foundation::Numerics::float2 visualSize{};
  if (auto visual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(element)) {
    visualOffset = visual.Offset();
    visualSize = visual.Size();
  }
  Wh_Log(L"[TBGEOM] %s class=%s name=%s aid=%s parent=%s/%s",
         tag,
         className.c_str(),
         name.c_str(),
         automationId.c_str(),
         parentClass.c_str(),
         parentName.c_str());
  // VA/HA use the Windows.UI.Xaml enum ordering: Top/Left=0, Center=1,
  // Bottom/Right=2, Stretch=3.
  int verticalAlignmentValue = -1;
  int horizontalAlignmentValue = -1;
  try { verticalAlignmentValue = static_cast<int>(element.VerticalAlignment()); } catch (...) {}
  try { horizontalAlignmentValue = static_cast<int>(element.HorizontalAlignment()); } catch (...) {}
  Wh_Log(L"    size Actual=%8.2fx%-8.2f W=%8.2f H=%8.2f MinW=%8.2f MaxW=%8.2f MinH=%8.2f MaxH=%8.2f VA=%d HA=%d Margin=(%.2f,%.2f,%.2f,%.2f)",
         element.ActualWidth(),
         element.ActualHeight(),
         element.Width(),
         element.Height(),
         element.MinWidth(),
         element.MaxWidth(),
         element.MinHeight(),
         element.MaxHeight(),
         verticalAlignmentValue,
         horizontalAlignmentValue,
         margin.Left,
         margin.Top,
         margin.Right,
         margin.Bottom);
  Wh_Log(L"    ActualOffset=(%.2f,%.2f,%.2f) VisualOffset=(%.2f,%.2f,%.2f) VisualSize=(%.2f,%.2f)",
         actualOffset.x,
         actualOffset.y,
         actualOffset.z,
         visualOffset.x,
         visualOffset.y,
         visualOffset.z,
         visualSize.x,
         visualSize.y);
  winrt::Windows::Foundation::Rect rect{};
  LogDebugRect(L"to-parent", parent ? TryGetDebugBoundsRelativeTo(element, parent, rect) : false, rect);
  LogDebugRect(L"to-repeater", taskbarFrameRepeater ? TryGetDebugBoundsRelativeTo(element, taskbarFrameRepeater, rect) : false, rect);
  LogDebugRect(L"to-rootGrid", rootGridTaskBar ? TryGetDebugBoundsRelativeTo(element, rootGridTaskBar, rect) : false, rect);
  LogDebugRect(L"to-taskFrame", taskFrame ? TryGetDebugBoundsRelativeTo(element, taskFrame, rect) : false, rect);
  LogDebugRect(L"to-xamlRoot", TryGetDebugBoundsRelativeTo(element, winrt::Windows::UI::Xaml::UIElement{nullptr}, rect), rect);
}
void LogAncestorGeometryChain(PCWSTR tag,
                              FrameworkElement element,
                              FrameworkElement const& rootGridTaskBar,
                              int maxDepth = 8) {
  Wh_Log(L"[TBGEOM] ancestor-chain for %s", tag);
  for (int depth = 0; element && depth < maxDepth; ++depth) {
    std::wstring className;
    std::wstring name;
    try { className = std::wstring(winrt::get_class_name(element).c_str()); } catch (...) { className = L"<class?>"; }
    try { name = std::wstring(element.Name().c_str()); } catch (...) { name = L""; }
    Thickness margin{};
    winrt::Windows::Foundation::Numerics::float3 actualOffset{};
    winrt::Windows::Foundation::Numerics::float3 visualOffset{};
    try { margin = element.Margin(); } catch (...) {}
    try { actualOffset = element.ActualOffset(); } catch (...) {}
    if (auto visual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(element)) {
      visualOffset = visual.Offset();
    }
    winrt::Windows::Foundation::Rect rect{};
    const bool okRoot = rootGridTaskBar && TryGetDebugBoundsRelativeTo(element, rootGridTaskBar, rect);
    int verticalAlignmentValue = -1;
    try { verticalAlignmentValue = static_cast<int>(element.VerticalAlignment()); } catch (...) {}
    Wh_Log(L"    #%d class=%s name=%s VA=%d Actual=%6.2fx%-6.2f ActualOffset=(%.2f,%.2f,%.2f) VisualOffset=(%.2f,%.2f,%.2f) Margin=(%.2f,%.2f,%.2f,%.2f) rootRect=%s X=%.2f Y=%.2f W=%.2f H=%.2f",
           depth,
           className.c_str(),
           name.c_str(),
           verticalAlignmentValue,
           element.ActualWidth(),
           element.ActualHeight(),
           actualOffset.x,
           actualOffset.y,
           actualOffset.z,
           visualOffset.x,
           visualOffset.y,
           visualOffset.z,
           margin.Left,
           margin.Top,
           margin.Right,
           margin.Bottom,
           okRoot ? L"ok" : L"--",
           okRoot ? rect.X : 0.0,
           okRoot ? rect.Y : 0.0,
           okRoot ? rect.Width : 0.0,
           okRoot ? rect.Height : 0.0);
    element = Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
  }
}
void LogTaskbarGeometryProbe(PCWSTR reason,
                             std::wstring const& monitorName,
                             FrameworkElement const& xamlRootContent,
                             FrameworkElement const& taskFrame,
                             FrameworkElement const& rootGridTaskBar,
                             FrameworkElement const& taskbarFrameRepeater,
                             FrameworkElement const& trayFrame,
                             FrameworkElement const& systemTrayFrameGrid,
                             FrameworkElement const& taskbarBackground,
                             FrameworkElement const& backgroundFillChild,
                             FrameworkElement const& startButton,
                             double rootWidth,
                             double childrenWidthTaskbarDbl,
                             double taskbarLeftEdge,
                             double taskbarRightEdge,
                             double startButtonLeft,
                             double startButtonTop,
                             double startButtonWidth,
                             double startButtonHeight,
                             double predictedCenteredTaskbarLeft,
                             bool isOverflowing,
                             bool taskbarLayoutIsEdgeClamped,
                             bool useStableStartButtonAnchor,
                             float targetContentLeft,
                             float targetContentWidth,
                             float targetTaskRootOffsetX,
                             float targetOffsetXTray,
                             float targetBackgroundLeftScreen,
                             float targetBackgroundRightScreen,
                             TaskbarState const& state) {
  Wh_Log(L"[TBGEOM] ===== %s monitor=%s overflow=%d edgeClamp=%d useStableStart=%d =====",
         reason,
         monitorName.c_str(),
         isOverflowing ? 1 : 0,
         taskbarLayoutIsEdgeClamped ? 1 : 0,
         useStableStartButtonAnchor ? 1 : 0);
  Wh_Log(L"[TBGEOM] scalars rootWidth=%.2f taskChildren=%.2f measuredEdges=[%.2f..%.2f] predictedLeft=%.2f",
         rootWidth,
         childrenWidthTaskbarDbl,
         taskbarLeftEdge,
         taskbarRightEdge,
         predictedCenteredTaskbarLeft);
  Wh_Log(L"[TBGEOM] startSample X=%.2f Y=%.2f W=%.2f H=%.2f stable=%d stableRect X=%.2f Y=%.2f W=%.2f H=%.2f stablePasses=%d",
         startButtonLeft,
         startButtonTop,
         startButtonWidth,
         startButtonHeight,
         state.hasStableStartButtonAnchorRect ? 1 : 0,
         state.stableStartButtonAnchorLeft,
         state.stableStartButtonAnchorTop,
         state.stableStartButtonAnchorWidth,
         state.stableStartButtonAnchorHeight,
         state.startButtonAnchorStablePasses);
  Wh_Log(L"[TBGEOM] targets contentLeft=%.2f contentWidth=%.2f rootOffsetX=%.2f trayOffsetX=%.2f bgScreen=[%.2f..%.2f]",
         targetContentLeft,
         targetContentWidth,
         targetTaskRootOffsetX,
         targetOffsetXTray,
         targetBackgroundLeftScreen,
         targetBackgroundRightScreen);
  LogElementGeometry(L"xamlRootContent", xamlRootContent, rootGridTaskBar, taskbarFrameRepeater, taskFrame);
  LogElementGeometry(L"taskFrame", taskFrame, rootGridTaskBar, taskbarFrameRepeater, taskFrame);
  LogElementGeometry(L"rootGridTaskBar", rootGridTaskBar, rootGridTaskBar, taskbarFrameRepeater, taskFrame);
  LogElementGeometry(L"repeater", taskbarFrameRepeater, rootGridTaskBar, taskbarFrameRepeater, taskFrame);
  LogElementGeometry(L"startButton", startButton, rootGridTaskBar, taskbarFrameRepeater, taskFrame);
  LogElementGeometry(L"trayFrame", trayFrame, rootGridTaskBar, taskbarFrameRepeater, taskFrame);
  LogElementGeometry(L"trayGrid", systemTrayFrameGrid, rootGridTaskBar, taskbarFrameRepeater, taskFrame);
  LogElementGeometry(L"taskbarBackground", taskbarBackground, rootGridTaskBar, taskbarFrameRepeater, taskFrame);
  LogElementGeometry(L"backgroundFill", backgroundFillChild, rootGridTaskBar, taskbarFrameRepeater, taskFrame);
  LogAncestorGeometryChain(L"startButton", startButton, rootGridTaskBar);
  LogAncestorGeometryChain(L"repeater", taskbarFrameRepeater, rootGridTaskBar);
  // Fork addition: SystemTrayFrameGrid -> SystemTrayFrame -> XAML root is the
  // chain that decides the tray's vertical placement, so log it alongside the
  // task-area chains.
  LogAncestorGeometryChain(L"trayGrid", systemTrayFrameGrid, rootGridTaskBar);
  Wh_Log(L"[TBGEOM] ===== end =====");
}
void UpdateGlobalSettings() {
  std::lock_guard<std::recursive_mutex> settingsLock(g_settingsMutex);
  auto getInt = [&](PCWSTR key) { return Wh_GetIntSetting(key); };
  auto clamp = [](int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; };
  // Fork addition: a setting's name starts with its group's (see
  // mod-settings.yml).
  // TaskItemsAlignment picks where the task buttons sit: at the bar's left edge
  // (`island`, the previous look) or on the screen's centre (`center`, as
  // Windows' own Center alignment does). The mod follows only this setting; it
  // does not read Windows' own. See ApplyStyle.
  g_settings.userDefinedCenterTaskItems =
      !g_unloading &&
      IsSettingOptionTai(L"Buttons.TaskItemsAlignment", L"center");
  // TaskbarWidthPercent pins the bar's width, as a share of each screen's
  // width, instead of letting the content (buttons, tray and TrayTaskGap)
  // decide it. 0 keeps the automatic width. See ApplyStyle.
  g_settings.userDefinedTaskbarWidthPercent = clamp(getInt(L"Size.TaskbarWidthPercent"), 0, 100);
  // Fork addition: TaskbarStyle, BackgroundStyle and NotificationCenter each
  // took the place of two on/off settings, whose flags they set.
  g_settings.userDefinedFullWidthTaskbarBackground = g_unloading || IsSettingOptionTai(L"Size.TaskbarStyle", L"fullWidth");
  g_settings.userDefinedFlatTaskbarBottomCorners =
      g_settings.userDefinedFullWidthTaskbarBackground ||
      IsSettingOptionTai(L"Size.TaskbarStyle", L"docked");
  g_settings.userDefinedIgnoreShowDesktopButton = (getInt(L"Tray.IgnoreShowDesktopButton") != 0);
  g_settings.userDefinedTrayAreaDivider = (getInt(L"Lines.TrayAreaDivider") != 0) && !g_unloading;
  g_settings.userDefinedAlignFlyoutInner = (getInt(L"Flyouts.AlignFlyoutInner") != 0);
  // Whether it is moved at all is read with the other Start button position
  // settings (see start_button_position.py).
  g_settings.userDefinedNotificationCenterPrimaryOnly = IsSettingOptionTai(L"Flyouts.NotificationCenter", L"primaryOnly");
  g_settings.userDefinedAutoHideShowUnderTaskbarOnly = (getInt(L"AutoHide.AutoHideShowUnderTaskbarOnly") != 0) && !g_unloading;
  g_settings.userDefinedAutoHideOnlyWhenCovered = (getInt(L"AutoHide.AutoHideOnlyWhenCovered") != 0);
  g_settings.userDefinedCustomizeTaskbarBackground = !IsSettingOptionTai(L"Background.BackgroundStyle", L"none");
  g_settings.userDefinedDisableCustomBlurBackground = IsSettingOptionTai(L"Background.BackgroundStyle", L"solid");
  // Fork addition: see OpenPopupLogFileTai.
  g_logFlyoutPlacementTai.store(getInt(L"LogFlyoutPlacement") != 0,
                                std::memory_order_relaxed);
  g_settings.userDefinedDividerLeftAligned = IsSettingOptionTai(L"Lines.AppsDividerAlignment", L"left");
  // Gaps & Padding (non-negative)
  g_settings.userDefinedTrayTaskGap = g_unloading ? 0 : std::max(0, getInt(L"Tray.TrayTaskGap"));
  g_settings.userDefinedTaskbarBackgroundHorizontalPadding = g_unloading ? 0 : std::max(0, getInt(L"Size.TaskbarBackgroundHorizontalPadding"));
  // Offset Y (negative up; non-positive settings sit on the screen edge)
  const int offsetY = std::max(-2, getInt(L"Size.TaskbarOffsetY"));
  g_settings.userDefinedTaskbarOffsetY =
      (g_unloading || g_settings.userDefinedFlatTaskbarBottomCorners)
          ? 0
          : -offsetY;
  // Height & Sizes
  int h = ClampInt(abs(ReadPositiveIntSettingOrDefault(L"Size.TaskbarHeight", kDefaultTaskbarHeight)),
                   kMinTaskbarHeight,
                   kMaxTaskbarHeight);
  g_settings.userDefinedTaskbarHeight = g_unloading ? kSystemMediumTaskbarButtonSize : h;
  int taskbarButtonSize = ClampInt(abs(ReadPositiveIntSettingOrDefault(L"Buttons.TaskbarButtonSize", kDefaultTaskbarButtonSize)),
                                   kMinTaskbarButtonSize,
                                   kMaxTaskbarButtonSize);
  g_settings.userDefinedTaskbarButtonSize = g_unloading ? kSystemMediumTaskbarButtonSize : taskbarButtonSize;
  const int maxTaskbarIconSize =
      GetMaxTaskbarIconSizeForLayout(static_cast<int>(g_settings.userDefinedTaskbarHeight),
                                     static_cast<int>(g_settings.userDefinedTaskbarButtonSize));
  int taskbarIconSize = ClampInt(abs(ReadPositiveIntSettingOrDefault(L"Buttons.TaskbarIconSize", kDefaultTaskbarIconSize)),
                                 kMinTaskbarIconSize,
                                 maxTaskbarIconSize);
  g_settings.userDefinedTaskbarIconSize = g_unloading ? kSystemMediumTaskbarIconSize : taskbarIconSize;
  // Fork addition: 0 leaves the size to Windows. See TrayOriginalTai.
  auto getTraySize = [&](PCWSTR key, int smallest) {
    const int size = g_unloading ? 0 : getInt(key);
    return size > 0 ? std::max(smallest, size) : 0;
  };
  g_settings.userDefinedTrayIconSize = getTraySize(L"Tray.TrayIconSize", kMinTrayIconSize);
  g_settings.userDefinedTrayButtonSize = getTraySize(L"Tray.TrayButtonSize", kMinTrayButtonSize);
  // Corner radii
  float tcr = float(fmax(0.0f, getInt(L"Size.TaskbarCornerRadius")));
  tcr = fmin(tcr, g_settings.userDefinedTaskbarHeight / 2.0f);
  g_settings.userDefinedTaskbarCornerRadius = g_unloading ? 0.0f : tcr;
  int btnCr = clamp(abs(getInt(L"Buttons.TaskButtonCornerRadius")), 0, g_settings.userDefinedTaskbarHeight / 2);
  g_settings.userDefinedTaskButtonCornerRadius = g_unloading ? 0 : btnCr;
  // Opacities & tints (0–100)
  int bgOp = clamp(abs(getInt(L"Background.TaskbarBackgroundOpacity")), 0, 100);
  g_settings.userDefinedTaskbarBackgroundOpacity = bgOp;
  g_settings.userDefinedTaskbarBackgroundTint = clamp(abs(getInt(L"Background.TaskbarBackgroundTint")), 0, 100);
  g_settings.userDefinedTaskbarBackgroundLuminosity = clamp(abs(getInt(L"Background.TaskbarBackgroundLuminosity")), 0, 100);
  g_settings.userDefinedTaskbarBackgroundBlurAmount = clamp(abs(getInt(L"Background.TaskbarBackgroundBlurAmount")), 0, 100);
  g_settings.userDefinedTaskbarBackgroundTintSaturation = clamp(abs(getInt(L"Background.TaskbarBackgroundTintSaturation")), 0, 500);
  g_settings.userDefinedTaskbarBackgroundInversion = clamp(abs(getInt(L"Background.TaskbarBackgroundInversion")), 0, 100);
  PCWSTR bgTintColor = Wh_GetStringSetting(L"Background.TaskbarBackgroundTintColor");
  g_settings.userDefinedTaskbarBackgroundTintColor = (bgTintColor && *bgTintColor) ? bgTintColor : L"{ThemeResource CardStrokeColorDefaultSolid}";
  if (bgTintColor) {
    Wh_FreeStringSetting(bgTintColor);
  }
  PCWSTR bgFallbackColor = Wh_GetStringSetting(L"Background.TaskbarBackgroundFallbackColor");
  g_settings.userDefinedTaskbarBackgroundFallbackColor = (bgFallbackColor && *bgFallbackColor) ? bgFallbackColor : L"{ThemeResource CardStrokeColorDefaultSolid}";
  if (bgFallbackColor) {
    Wh_FreeStringSetting(bgFallbackColor);
  }
  // Border opacity: 0–255
  int bOp = clamp(abs(getInt(L"Lines.TaskbarBorderOpacity")), 0, 100);
  g_settings.userDefinedTaskbarBorderOpacity = uint8_t(round(bOp * 2.55f));
  // Border thickness: 0.0–10.0 (10% of [0–100])
  g_settings.userDefinedTaskbarBorderThickness = g_unloading ? 0.0f : (clamp(abs(getInt(L"Lines.TaskbarBorderThickness")), 0, 100) * 0.1f);
  g_settings.userDefinedAppsDividerThickness = g_unloading ? 0.0f : (clamp(abs(getInt(L"Lines.AppsDividerThickness")), 0, 100) * 0.1f);
  g_settings.userDefinedAppsDividerVerticalScale = g_unloading ? 0.0f : (clamp(abs(getInt(L"Lines.AppsDividerVerticalScale")), 0, 100) / 100.0f);
  // Border color
  PCWSTR originalHex = Wh_GetStringSetting(L"Lines.TaskbarBorderColorHex");
  PCWSTR hex = originalHex;
  if (!hex || *hex == L'\0') {
    hex = L"#ffffff";
  }
  if (*hex == L'#') ++hex;
  unsigned int r = 255, g = 255, b = 255;
  if (swscanf_s(hex, L"%02x%02x%02x", &r, &g, &b) != 3) {
    r = g = b = 255;
  }
  g_settings.borderColorR = r;
  g_settings.borderColorG = g;
  g_settings.borderColorB = b;
  if (originalHex) {
    Wh_FreeStringSetting(originalHex);
  }
  // String list
  PCWSTR dividerAppNames = Wh_GetStringSetting(L"Lines.DividedAppNames");
  CompileDividedAppPatternsTai(SplitAndTrim(dividerAppNames));
  if (dividerAppNames) {
    Wh_FreeStringSetting(dividerAppNames);
  }
}
bool HasInvalidSettings() {
  std::lock_guard<std::recursive_mutex> settingsLock(g_settingsMutex);
  if (g_settings.userDefinedTrayTaskGap < 0) return true;
  if (g_settings.userDefinedTaskbarBackgroundHorizontalPadding < 0) return true;
  if ((int)g_settings.userDefinedTaskbarOffsetY < -2 && !g_settings.userDefinedFlatTaskbarBottomCorners) return true;
  if (g_settings.userDefinedTaskbarHeight < kMinTaskbarHeight || g_settings.userDefinedTaskbarHeight > kMaxTaskbarHeight) return true;
  if (g_settings.userDefinedTaskbarIconSize <= 0) return true;
  if (g_settings.userDefinedTaskbarButtonSize <= 0) return true;
  if (g_settings.userDefinedTaskbarCornerRadius < 0.0f || g_settings.userDefinedTaskbarCornerRadius > (g_settings.userDefinedTaskbarHeight / 2.0f)) return true;
  if (g_settings.userDefinedTaskButtonCornerRadius < 0 || g_settings.userDefinedTaskButtonCornerRadius > (g_settings.userDefinedTaskbarHeight / 2)) return true;
  if (g_settings.userDefinedTaskbarBackgroundOpacity > 100) return true;
  if (g_settings.userDefinedTaskbarBackgroundTint > 100) return true;
  if (g_settings.userDefinedTaskbarBackgroundLuminosity > 100) return true;
  if (g_settings.userDefinedTaskbarBackgroundBlurAmount > 100) return true;
  if (g_settings.userDefinedTaskbarBackgroundTintSaturation > 500) return true;
  if (g_settings.userDefinedTaskbarBackgroundInversion > 100) return true;
  if (g_settings.userDefinedTaskbarBorderOpacity > 255) return true;
  if (g_settings.userDefinedTaskbarBorderThickness < 0.0 || g_settings.userDefinedTaskbarBorderThickness > 10.0) return true;
  return false;
}
void LogAllSettings() {
  std::lock_guard<std::recursive_mutex> settingsLock(g_settingsMutex);
  Wh_Log(L"setting %d %s", g_settings.userDefinedTrayTaskGap, L"userDefinedTrayTaskGap");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundHorizontalPadding, L"userDefinedTaskbarBackgroundHorizontalPadding");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarOffsetY, L"userDefinedTaskbarOffsetY");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarHeight, L"userDefinedTaskbarHeight");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarIconSize, L"userDefinedTaskbarIconSize");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTrayIconSize, L"userDefinedTrayIconSize");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarButtonSize, L"userDefinedTaskbarButtonSize");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTrayButtonSize, L"userDefinedTrayButtonSize");
  Wh_Log(L"setting %d %s", (int)g_settings.userDefinedTaskbarCornerRadius, L"userDefinedTaskbarCornerRadius");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskButtonCornerRadius, L"userDefinedTaskButtonCornerRadius");
  Wh_Log(L"setting %d %s", g_settings.userDefinedFlatTaskbarBottomCorners ? 1 : 0, L"userDefinedFlatTaskbarBottomCorners");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundOpacity, L"userDefinedTaskbarBackgroundOpacity");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundTint, L"userDefinedTaskbarBackgroundTint");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundLuminosity, L"userDefinedTaskbarBackgroundLuminosity");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundBlurAmount, L"userDefinedTaskbarBackgroundBlurAmount");
  Wh_Log(L"setting %s %s", g_settings.userDefinedTaskbarBackgroundTintColor.c_str(), L"userDefinedTaskbarBackgroundTintColor");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundTintSaturation, L"userDefinedTaskbarBackgroundTintSaturation");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundInversion, L"userDefinedTaskbarBackgroundInversion");
  Wh_Log(L"setting %s %s", g_settings.userDefinedTaskbarBackgroundFallbackColor.c_str(), L"userDefinedTaskbarBackgroundFallbackColor");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBorderOpacity, L"userDefinedTaskbarBorderOpacity");
  Wh_Log(L"setting %d %s", (int)(g_settings.userDefinedTaskbarBorderThickness * 100.0 / 10.0), L"userDefinedTaskbarBorderThickness (scaled)");
  Wh_Log(L"setting %d %s", g_settings.userDefinedFullWidthTaskbarBackground ? 1 : 0, L"userDefinedFullWidthTaskbarBackground");
  Wh_Log(L"setting %d %s", g_settings.userDefinedCenterTaskItems ? 1 : 0, L"userDefinedCenterTaskItems");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarWidthPercent, L"userDefinedTaskbarWidthPercent");
  Wh_Log(L"setting %d %s", g_settings.userDefinedIgnoreShowDesktopButton ? 1 : 0, L"userDefinedIgnoreShowDesktopButton");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTrayAreaDivider ? 1 : 0, L"userDefinedTrayAreaDivider");
  Wh_Log(L"setting %d %s", g_settings.borderColorR, L"borderColorR");
  Wh_Log(L"setting %d %s", g_settings.borderColorG, L"borderColorG");
  Wh_Log(L"setting %d %s", g_settings.borderColorB, L"borderColorB");
  Wh_Log(L"setting %d %s", g_settings.userDefinedCustomizeTaskbarBackground ? 1 : 0, L"userDefinedCustomizeTaskbarBackground");
  Wh_Log(L"setting %d %s", g_settings.userDefinedDisableCustomBlurBackground ? 1 : 0, L"userDefinedDisableCustomBlurBackground");
}
// ---------------------------------------------------------------------------
// Fork addition: clip the taskbar window's clickable region to the visible
// island.
//
// The mod condenses the taskbar visually, but Shell_TrayWnd itself stays full
// monitor width, so right-clicks (and the "Task Manager / Taskbar settings"
// menu) land on the empty strips either side of the island. SetWindowRgn makes
// the OS route mouse input only to pixels inside the island; SetWindowRgn(NULL)
// restores the full-width clickable area.
//
// Inputs are monitor-relative DIPs and must already be POST island-scale: the
// island is shrunk with a composition Visual.Scale when it would overflow, so
// feeding pre-scale geometry here would clip a region wider than what is
// actually drawn. Only the X axis is clipped -- the full window height stays
// clickable.
//
// Windows sets and clears this region too. It clips an auto-hidden taskbar to
// the sliver still on its monitor, so the rest cannot show on a neighbouring
// monitor, and clears the region again when the taskbar comes back. So while
// the taskbar is not entirely on its monitor the region is left to Windows, or
// to the reveal zone (see TaskbarRevealZoneTai), and otherwise it is checked
// against the window on every pass rather than set only
// when the island moves: that missed Windows clearing it, and never undid a
// region written to the wrong taskbar, which clipped the island mid-way on a
// laptop below an external monitor (upstream issue #32).
static bool IsTaskbarWindowOnItsMonitorTai(HWND taskbarWindow,
                                           RECT const& windowRect) {
  MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
  if (!GetMonitorInfoW(GetTaskbarMonitorTai(taskbarWindow), &monitorInfo)) {
    return false;
  }
  RECT const& monitor = monitorInfo.rcMonitor;
  return windowRect.left >= monitor.left && windowRect.top >= monitor.top &&
         windowRect.right <= monitor.right &&
         windowRect.bottom <= monitor.bottom;
}
// Fork addition: the taskbar window on a monitor, for callers that have only
// its name. Explorer keeps one taskbar per monitor.
static HWND FindTaskbarWindowForMonitorTai(std::wstring const& monitorName) {
  struct Context {
    const std::wstring* monitorName;
    HWND window;
  } context{&monitorName, nullptr};
  EnumWindows(
      [](HWND hWnd, LPARAM lParam) -> BOOL {
        auto* context = reinterpret_cast<Context*>(lParam);
        DWORD pid = 0;
        if (!GetWindowThreadProcessId(hWnd, &pid) ||
            pid != GetCurrentProcessId() || !IsTaskbarWindowClassTai(hWnd)) {
          return TRUE;
        }
        if (GetMonitorName(GetTaskbarMonitorTai(hWnd)) !=
            *context->monitorName) {
          return TRUE;
        }
        context->window = hWnd;
        return FALSE;
      },
      reinterpret_cast<LPARAM>(&context));
  return context.window;
}
// Fork addition: an auto-hidden taskbar comes back only when the mouse reaches
// the screen edge under the island, not anywhere along that edge
// (AutoHideShowUnderTaskbarOnly).
//
// Windows leaves a 2px sliver of an auto-hidden taskbar on its monitor, and the
// mouse hitting it brings the taskbar back: the taskbar's WM_NCHITTEST handler
// (TrayUI::WndProc, CSecondaryTray::_OnNCHitTest) starts the unhide timer. The
// window is as wide as the monitor, so that is the whole edge. Hit testing
// honours the window region, so while the taskbar is off its monitor the region
// is cut to the island, and the rest of the edge goes to the windows behind it.
//
// Windows sets a region on a hidden taskbar itself when the part parked off its
// monitor would land on another monitor (TrayUI::_ClipInternal): with a laptop
// below an external screen, the external's taskbar would otherwise lie across
// the top of the laptop's. It sets that as the taskbar slides out, and clears
// it as the taskbar comes back. So Windows' region is only ever narrowed,
// keeping its height, and a region the mod sets itself always has the window's
// full height. Windows never clears a region it did not set, and a full-height
// region is still right once the taskbar is back, even when another mod
// ("Taskbar Auto-Hide Instant Show") slides it in from the hidden position
// after Windows has cleared its own.
//
// SetWindowRgn_Hook narrows Windows' region as it is set, SetWindowPos_Hook
// cuts the region when the taskbar moves off its monitor, and each pass does
// the same from UpdateTaskbarWindowRegion, which also records the island.
// Once the taskbar is back on its monitor, UpdateTaskbarWindowRegion clips it
// as usual.
struct TaskbarRevealZoneTai {
  // The island, in window pixels. Empty while the setting is off.
  int islandLeft = 0;
  int islandRight = 0;
  // The region Windows last set on the window, put back when the setting is
  // turned off or the mod unloads. Windows' region is always a rectangle.
  bool hasWindowsRegion = false;
  RECT windowsRegion{};
  // The window's region is the reveal zone's.
  bool applied = false;
};
static std::mutex g_taskbarRevealZonesMutexTai;
static std::unordered_map<HWND, TaskbarRevealZoneTai> g_taskbarRevealZonesTai;
// A SetWindowRgn call of the mod's, which SetWindowRgn_Hook lets through. It is
// matched on its arguments, so a region Windows sets from inside the call (the
// taskbar handles the WM_WINDOWPOSCHANGED it sends) is still seen as Windows'.
struct OwnTaskbarRegionCallTai {
  HWND window;
  HRGN region;
  bool pending;
};
thread_local OwnTaskbarRegionCallTai g_ownTaskbarRegionCallTai{};
// Fork addition. Under the XAML island the taskbar window has a surface of its
// own: where it's black it's see-through, and anything else shows wherever the
// XAML is see-through too. That includes the window's full height above and
// below the island, which the region keeps for the auto-hide edge. White left
// in that surface beside the island showed as strips above the island's ends
// once the island reached over it, until Explorer was restarted. So each time
// a taskbar's region changes, the surface it lets through is painted black.
static void ClearTaskbarWindowSurfaceTai(HWND taskbarWindow) {
  RECT windowRect{};
  if (!GetWindowRect(taskbarWindow, &windowRect)) {
    return;
  }
  // Not clipped to the child windows: the XAML island's covers the whole
  // window, but draws nothing into this surface.
  HDC dc = GetDCEx(taskbarWindow, nullptr, DCX_WINDOW | DCX_CACHE);
  if (!dc) {
    return;
  }
  const RECT fill{0, 0, windowRect.right - windowRect.left,
                  windowRect.bottom - windowRect.top};
  FillRect(dc, &fill, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
  ReleaseDC(taskbarWindow, dc);
}
static void SetOwnTaskbarWindowRegionTai(HWND taskbarWindow, HRGN region) {
  g_ownTaskbarRegionCallTai = {taskbarWindow, region, true};
  // SetWindowRgn takes ownership of region; do not DeleteObject after.
  if (SetWindowRgn(taskbarWindow, region, TRUE)) {
    ClearTaskbarWindowSurfaceTai(taskbarWindow);
  }
  g_ownTaskbarRegionCallTai.pending = false;
}
static bool IsOwnTaskbarRegionCallTai(HWND window, HRGN region) {
  auto& call = g_ownTaskbarRegionCallTai;
  if (!call.pending || call.window != window || call.region != region) {
    return false;
  }
  call.pending = false;
  return true;
}
// The region of a taskbar that is off its monitor: Windows' region, or else the
// whole window, cut to the island.
static bool GetTaskbarRevealRegionTai(TaskbarRevealZoneTai const& zone,
                                      RECT const& windowRect,
                                      RECT* region) {
  if (zone.islandRight <= zone.islandLeft) {
    return false;
  }
  const RECT base = zone.hasWindowsRegion
                        ? zone.windowsRegion
                        : RECT{0, 0, windowRect.right - windowRect.left,
                               windowRect.bottom - windowRect.top};
  const RECT island{zone.islandLeft, base.top, zone.islandRight, base.bottom};
  return IntersectRect(region, &base, &island) != FALSE;
}
// Records the island, from UpdateTaskbarWindowRegion. islandRegionBox is the
// bounds of the region it set, which is not Windows'.
static void SetTaskbarIslandSpanTai(HWND taskbarWindow,
                                    int left,
                                    int right,
                                    bool onMonitor,
                                    RECT const& islandRegionBox) {
  std::lock_guard<std::mutex> lock(g_taskbarRevealZonesMutexTai);
  auto it = g_taskbarRevealZonesTai.find(taskbarWindow);
  if (it == g_taskbarRevealZonesTai.end()) {
    std::erase_if(g_taskbarRevealZonesTai,
                  [](auto const& entry) { return !IsWindow(entry.first); });
    // A region Windows set before the mod loaded, or before the setting was
    // turned on. Windows' region is gone once the taskbar is back on its
    // monitor, so it is whatever region a taskbar off its monitor has, other
    // than the island's.
    TaskbarRevealZoneTai zone;
    zone.hasWindowsRegion =
        !onMonitor &&
        GetWindowRgnBox(taskbarWindow, &zone.windowsRegion) != ERROR &&
        !EqualRect(&zone.windowsRegion, &islandRegionBox);
    it = g_taskbarRevealZonesTai.emplace(taskbarWindow, zone).first;
  }
  it->second.islandLeft = left;
  it->second.islandRight = right;
}
// Stops cutting the taskbar's region to the island, and puts back Windows'
// region where it had been cut. Returns true when the window is left with a
// region of Windows', which must stay.
static bool RestoreTaskbarRevealZoneTai(HWND taskbarWindow) {
  bool restore = false;
  TaskbarRevealZoneTai zone;
  {
    std::lock_guard<std::mutex> lock(g_taskbarRevealZonesMutexTai);
    auto it = g_taskbarRevealZonesTai.find(taskbarWindow);
    if (it == g_taskbarRevealZonesTai.end()) {
      return false;
    }
    restore = it->second.applied;
    it->second.islandLeft = 0;
    it->second.islandRight = 0;
    it->second.applied = false;
    zone = it->second;
  }
  if (restore) {
    Wh_Log(L"[RevealZone] %p restored", taskbarWindow);
    SetOwnTaskbarWindowRegionTai(
        taskbarWindow, zone.hasWindowsRegion
                           ? CreateRectRgnIndirect(&zone.windowsRegion)
                           : nullptr);
    return zone.hasWindowsRegion;
  }
  RECT current{};
  return zone.hasWindowsRegion &&
         GetWindowRgnBox(taskbarWindow, &current) != ERROR &&
         EqualRect(&current, &zone.windowsRegion);
}
static void ClearTaskbarRevealZonesTai() {
  std::lock_guard<std::mutex> lock(g_taskbarRevealZonesMutexTai);
  g_taskbarRevealZonesTai.clear();
}
// Cuts the region of a taskbar that is off its monitor to the island.
static void ApplyTaskbarRevealZoneTai(HWND taskbarWindow,
                                      RECT const& windowRect) {
  RECT region{};
  {
    std::lock_guard<std::mutex> lock(g_taskbarRevealZonesMutexTai);
    auto it = g_taskbarRevealZonesTai.find(taskbarWindow);
    if (it == g_taskbarRevealZonesTai.end() ||
        !GetTaskbarRevealRegionTai(it->second, windowRect, &region)) {
      return;
    }
    RECT current{};
    if (it->second.applied &&
        GetWindowRgnBox(taskbarWindow, &current) == SIMPLEREGION &&
        EqualRect(&current, &region)) {
      return;
    }
    it->second.applied = true;
  }
  Wh_Log(L"[RevealZone] %p cut to (%ld,%ld)-(%ld,%ld)", taskbarWindow,
         region.left, region.top, region.right, region.bottom);
  SetOwnTaskbarWindowRegionTai(taskbarWindow, CreateRectRgnIndirect(&region));
}
// From SetWindowPos_Hook, once a taskbar window has moved.
static void ApplyTaskbarRevealZoneAfterMoveTai(HWND taskbarWindow) {
  RECT windowRect{};
  if (GetWindowRect(taskbarWindow, &windowRect) &&
      !IsTaskbarWindowOnItsMonitorTai(taskbarWindow, windowRect)) {
    ApplyTaskbarRevealZoneTai(taskbarWindow, windowRect);
  }
}
// From SetWindowRgn_Hook, for a region set in Explorer other than by the mod.
// Records Windows' region on a taskbar, and returns the region to set in its
// place.
static HRGN FitWindowsTaskbarRegionTai(HWND window, HRGN region) {
  DWORD processId = 0;
  RECT windowRect{};
  if (!window || !GetWindowThreadProcessId(window, &processId) ||
      processId != GetCurrentProcessId() ||
      !IsTaskbarWindowClassTai(window) ||
      !GetWindowRect(window, &windowRect)) {
    return region;
  }
  RECT fitted{};
  {
    std::lock_guard<std::mutex> lock(g_taskbarRevealZonesMutexTai);
    auto it = g_taskbarRevealZonesTai.find(window);
    if (it == g_taskbarRevealZonesTai.end()) {
      return region;
    }
    auto& zone = it->second;
    zone.hasWindowsRegion =
        region && GetRgnBox(region, &zone.windowsRegion) != ERROR;
    zone.applied = false;
    // Windows clearing its region as the taskbar comes back on its monitor:
    // from here the region is UpdateTaskbarWindowRegion's.
    if (!region && IsTaskbarWindowOnItsMonitorTai(window, windowRect)) {
      return region;
    }
    if (!GetTaskbarRevealRegionTai(zone, windowRect, &fitted)) {
      return region;
    }
    zone.applied = true;
  }
  HRGN fittedRegion = CreateRectRgnIndirect(&fitted);
  if (!fittedRegion) {
    return region;
  }
  Wh_Log(L"[RevealZone] %p Windows' region cut to (%ld,%ld)-(%ld,%ld)",
         window, fitted.left, fitted.top, fitted.right, fitted.bottom);
  if (region) {
    // SetWindowRgn would have taken ownership of it.
    DeleteObject(region);
  }
  return fittedRegion;
}
// From UpdateTaskbarWindowRegion, about to clip a taskbar that is on its
// monitor. True when the region is still the reveal zone's, which has the
// island's bounds but square corners.
static bool TakeTaskbarRevealZoneAppliedTai(HWND taskbarWindow) {
  std::lock_guard<std::mutex> lock(g_taskbarRevealZonesMutexTai);
  auto it = g_taskbarRevealZonesTai.find(taskbarWindow);
  if (it == g_taskbarRevealZonesTai.end() || !it->second.applied) {
    return false;
  }
  it->second.applied = false;
  return true;
}
// Fork addition: with m417z's "Taskbar auto-hide when maximized", a window hides
// the taskbar only when it touches the island, not anywhere along the bottom of
// the monitor (AutoHideOnlyWhenCovered).
//
// That mod keeps the taskbar shown until a window is maximized or overlaps it.
// For the overlap it asks the main taskbar's window procedure where a monitor's
// taskbar is, with a message of its own, and gets the strip Windows keeps for
// the taskbar, as wide as the monitor. So a window beside the island hid the
// taskbar without touching it. Telegram Desktop's own notifications did: it
// puts them in a corner of the work area, the bottom right one by default, and
// the work area includes the strip while the taskbar auto-hides. So could the
// redesigned Start menu, on the monitor beside the one it opened on: its window
// is as wide as its monitor, and moving its panel to the island (see
// StartMenuFrameRecordTai) can push the window's edge onto the next one.
//
// The strip is cut to the island once the message has been handled, so it
// doesn't matter which of the two mods hooked the window procedure first.
struct TaskbarIslandTai {
  // In the coordinates of the window's region.
  int left = 0;
  int right = 0;
  // The window's width they belong to. When the taskbar moves to a monitor of
  // another width, they are out of date until the next ApplyStyle pass.
  int windowWidth = 0;
  // The last answer given, to log changes only.
  RECT answer{};
};
static std::mutex g_taskbarIslandsMutexTai;
static std::unordered_map<HWND, TaskbarIslandTai> g_taskbarIslandsTai;
// From UpdateTaskbarWindowRegion, on each pass and for hidden taskbars too.
static void RecordTaskbarIslandTai(HWND taskbarWindow, int left, int right,
                                   int windowWidth) {
  std::lock_guard<std::mutex> lock(g_taskbarIslandsMutexTai);
  auto it = g_taskbarIslandsTai.find(taskbarWindow);
  if (it == g_taskbarIslandsTai.end()) {
    std::erase_if(g_taskbarIslandsTai,
                  [](auto const& entry) { return !IsWindow(entry.first); });
    it = g_taskbarIslandsTai.try_emplace(taskbarWindow).first;
  }
  it->second.left = left;
  it->second.right = right;
  it->second.windowWidth = windowWidth;
}
// For a taskbar drawn over its whole width.
static void ForgetTaskbarIslandTai(HWND taskbarWindow) {
  std::lock_guard<std::mutex> lock(g_taskbarIslandsMutexTai);
  g_taskbarIslandsTai.erase(taskbarWindow);
}
// From TrayUI_WndProc_Hook, for every message, after it was handled.
static void CutAutoHideRectToIslandTai(UINT Msg, WPARAM wParam, LPARAM lParam) {
  static const UINT autoHideRectMessage = RegisterWindowMessageW(
      L"Windhawk_GetTaskbarRect_taskbar-auto-hide-when-maximized");
  if (Msg != autoHideRectMessage || !autoHideRectMessage || !lParam ||
      !GetUserDefinedAutoHideOnlyWhenCovered()) {
    return;
  }
  const auto monitor = reinterpret_cast<HMONITOR>(wParam);
  RECT& strip = *reinterpret_cast<RECT*>(lParam);
  // Empty when the monitor has no taskbar. The island is only known along a
  // horizontal one.
  if (IsRectEmpty(&strip) ||
      strip.right - strip.left < strip.bottom - strip.top) {
    return;
  }
  std::lock_guard<std::mutex> lock(g_taskbarIslandsMutexTai);
  for (auto& [taskbarWindow, island] : g_taskbarIslandsTai) {
    RECT window{};
    if (!GetWindowRect(taskbarWindow, &window) ||
        GetTaskbarMonitorTai(taskbarWindow) != monitor) {
      continue;
    }
    if (window.right - window.left != island.windowWidth) {
      return;
    }
    // Hiding only moves the window up and down, so its left and right edges
    // hold for a hidden taskbar too. A mirrored window's region is measured
    // from its right edge.
    const bool mirrored =
        GetWindowLongPtrW(taskbarWindow, GWL_EXSTYLE) & WS_EX_LAYOUTRTL;
    const RECT visible{
        mirrored ? window.right - island.right : window.left + island.left,
        strip.top,
        mirrored ? window.right - island.left : window.left + island.right,
        strip.bottom};
    RECT answer{};
    if (!IntersectRect(&answer, &strip, &visible)) {
      return;
    }
    if (!EqualRect(&answer, &island.answer)) {
      Wh_Log(L"[AutoHide] %p: windows hide it at x %ld to %ld, not %ld to %ld",
             taskbarWindow, answer.left, answer.right, strip.left,
             strip.right);
      island.answer = answer;
    }
    strip = answer;
    return;
  }
}
// Fork addition: Windows switched its auto-hide off when a monitor dropped out
// and came back, and the taskbar then stayed on screen until Explorer was
// restarted.
//
// A screen edge belongs to the first auto-hide bar that claims it. When the
// main monitor comes back, Windows can set up a second taskbar on it before the
// main one has moved there, and the main one then finds its edge taken. It
// posts itself a message (TrayUI::_AutoHideCollision), and that one switches
// auto-hide off and shows "A toolbar is already hidden on this side of your
// screen".
//
// If it is one of Windows' own taskbars that has the edge, the main one now
// gets it, and the message is dropped. If it is a bar of another program,
// Windows gets the message.
constexpr UINT kAutoHideCollisionMessageTai = WM_USER + 0x153;
static bool SetAutoHideEdgeTai(HWND taskbarWindow,
                               HMONITOR monitor,
                               UINT edge,
                               bool claim) {
  MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
  if (!GetMonitorInfoW(monitor, &monitorInfo)) {
    return false;
  }
  APPBARDATA bar{};
  bar.cbSize = sizeof(bar);
  bar.hWnd = taskbarWindow;
  bar.uEdge = edge;
  bar.rc = monitorInfo.rcMonitor;
  bar.lParam = claim;
  return SHAppBarMessage(ABM_SETAUTOHIDEBAREX, &bar) != 0;
}
// True if the edge was free, or the taskbar had it already.
//
// A claim for an edge that the window has makes ABM_GETAUTOHIDEBAREX say that
// no window has it, until the next new claim. Maximized apps ask that, to leave
// a hidden bar's edge free. So the edge is given up and claimed again.
static bool ClaimAutoHideEdgeTai(HWND taskbarWindow,
                                 HMONITOR monitor,
                                 UINT edge) {
  return SetAutoHideEdgeTai(taskbarWindow, monitor, edge, true) &&
         SetAutoHideEdgeTai(taskbarWindow, monitor, edge, false) &&
         SetAutoHideEdgeTai(taskbarWindow, monitor, edge, true);
}
// False if a bar of another program has the main taskbar's edge.
static bool TakeAutoHideEdgeTai(HWND mainTaskbarWindow) {
  APPBARDATA position{};
  position.cbSize = sizeof(position);
  SHAppBarMessage(ABM_GETTASKBARPOS, &position);
  const UINT edge = position.uEdge;
  const HMONITOR monitor = GetTaskbarMonitorTai(mainTaskbarWindow);
  if (ClaimAutoHideEdgeTai(mainTaskbarWindow, monitor, edge)) {
    return true;
  }
  // All of Windows' taskbars are on this thread.
  std::vector<HWND> taskbarWindows;
  EnumThreadWindows(
      GetCurrentThreadId(),
      [](HWND window, LPARAM lParam) -> BOOL {
        if (IsTaskbarWindowClassTai(window)) {
          reinterpret_cast<std::vector<HWND>*>(lParam)->push_back(window);
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&taskbarWindows));
  for (HWND window : taskbarWindows) {
    // The edge is taken, so only the window that has it can claim it.
    if (!ClaimAutoHideEdgeTai(window, monitor, edge)) {
      continue;
    }
    SetAutoHideEdgeTai(window, monitor, edge, false);
    ClaimAutoHideEdgeTai(mainTaskbarWindow, monitor, edge);
    // Windows doesn't do this when it moves the window to its own monitor.
    const HMONITOR ownMonitor = GetTaskbarMonitorTai(window);
    if (ownMonitor != monitor) {
      ClaimAutoHideEdgeTai(window, ownMonitor, edge);
    }
    return true;
  }
  return false;
}
// From TrayUI_WndProc_Hook, for every message, before Windows handles it. True
// if Windows is not to.
static bool HandleAutoHideCollisionTai(HWND taskbarWindow,
                                       UINT Msg,
                                       WPARAM wParam) {
  // wParam is whether auto-hide was on. If not, it was being switched on.
  if (Msg != kAutoHideCollisionMessageTai || !wParam || g_unloading) {
    return false;
  }
  // An earlier message may have switched it off.
  APPBARDATA state{};
  state.cbSize = sizeof(state);
  if (!(SHAppBarMessage(ABM_GETSTATE, &state) & ABS_AUTOHIDE)) {
    return false;
  }
  const bool taken = TakeAutoHideEdgeTai(taskbarWindow);
  Wh_Log(L"[AutoHide] %p: another bar had its edge, %s", taskbarWindow,
         taken ? L"taken back" : L"and it isn't Windows' own");
  return taken;
}
// The clip for an island that now spans left to right. See TaskbarClipHoldTai.
static void UpdateTaskbarClipHoldTai(TaskbarClipHoldTai& hold,
                                     int left,
                                     int right,
                                     int windowWidth,
                                     int64_t nowMs) {
  if (hold.clipRight <= hold.clipLeft || hold.windowWidth != windowWidth) {
    // The first clip, or the taskbar is on a monitor of another width now.
    hold = {left, right, left, right, windowWidth, 0};
    return;
  }
  if (left != hold.islandLeft || right != hold.islandRight) {
    hold.islandLeft = left;
    hold.islandRight = right;
    hold.clipLeft = std::min(hold.clipLeft, left);
    hold.clipRight = std::max(hold.clipRight, right);
    hold.releaseMs = nowMs + kTaskbarClipHoldMs;
  }
  if (nowMs >= hold.releaseMs ||
      (hold.clipLeft == left && hold.clipRight == right)) {
    hold.clipLeft = left;
    hold.clipRight = right;
    hold.releaseMs = 0;
  }
}
// regionBox holds the bounds of the region this function last set, which is
// how a region of Windows' is told apart from the mod's. force re-applies a
// region the window already has the bounds of, for when only its corner
// radius changed. Returns false when the window is not on its monitor.
bool UpdateTaskbarWindowRegion(HWND taskbarWindow,
                               float visibleXDip,
                               float visibleWidthDip,
                               float cornerRadiusDip,
                               float rasterizationScale,
                               bool force,
                               RECT* regionBox,
                               TaskbarClipHoldTai* clipHold) {
  RECT wnd{};
  if (!taskbarWindow || !GetWindowRect(taskbarWindow, &wnd)) {
    return false;
  }
  const int wndW = wnd.right - wnd.left;
  const int wndH = wnd.bottom - wnd.top;
  if (wndW <= 0 || wndH <= 0) {
    return false;
  }
  const float scale = rasterizationScale > 0.0f ? rasterizationScale : 1.0f;
  // Fork addition: the clip reaches one pixel past each edge of the island.
  // The island's edges seldom fall on a pixel boundary: its width is drawn
  // unrounded, and scaled when the island shrinks on overflow. The pixel an
  // edge falls in holds the outer column of the island's border, while the
  // edges handed in here are rounded to whole pixels, up to a pixel away. So
  // the nearest pixel alone cut the border off the right end about half the
  // time, at any display scale.
  int x1 = static_cast<int>(std::lround(visibleXDip * scale)) - 1;
  int x2 = static_cast<int>(
      std::lround((visibleXDip + visibleWidthDip) * scale)) + 1;
  if (x1 < 0) x1 = 0;
  if (x2 > wndW) x2 = wndW;
  const bool onMonitor = IsTaskbarWindowOnItsMonitorTai(taskbarWindow, wnd);
  // Fork addition: see TaskbarIslandTai.
  if (x2 - x1 >= 10) {
    RecordTaskbarIslandTai(taskbarWindow, x1, x2, wndW);
    // Fork addition: see TaskbarClipHoldTai. From here on, x1 and x2 are the
    // clip's. The region of a taskbar off its monitor is cut to them as well,
    // since it may be sliding out or in while its island shrinks.
    const int64_t nowMs = DelayedApplyNowMs();
    UpdateTaskbarClipHoldTai(*clipHold, x1, x2, wndW, nowMs);
    if (clipHold->releaseMs) {
      RequestTaskbarPassTai(taskbarWindow, clipHold->releaseMs - nowMs);
    }
    x1 = clipHold->clipLeft;
    x2 = clipHold->clipRight;
  } else {
    ForgetTaskbarIslandTai(taskbarWindow);
    *clipHold = {};
  }
  // Fork addition: see TaskbarRevealZoneTai. Too small an island is not used,
  // as for the clip below.
  const bool revealZone =
      GetUserDefinedAutoHideShowUnderTaskbarOnly() && x2 - x1 >= 10;
  if (revealZone) {
    SetTaskbarIslandSpanTai(taskbarWindow, x1, x2, onMonitor, *regionBox);
  } else {
    RestoreTaskbarRevealZoneTai(taskbarWindow);
  }
  RECT current{};
  const int currentType = GetWindowRgnBox(taskbarWindow, &current);
  const bool hasRegion =
      currentType == SIMPLEREGION || currentType == COMPLEXREGION;
  const bool hasOwnRegion = hasRegion && EqualRect(&current, regionBox);
  if (!onMonitor) {
    // Auto-hidden, or sliding in or out. The region is cut to the island, or
    // else the clip goes, so that anywhere along the screen edge brings the
    // taskbar back, as without the mod.
    if (revealZone) {
      ApplyTaskbarRevealZoneTai(taskbarWindow, wnd);
    } else if (hasOwnRegion) {
      SetOwnTaskbarWindowRegionTai(taskbarWindow, nullptr);
    }
    return false;
  }
  if (x2 - x1 < 10) {
    // Too small to be useful; fall back to the full window rather than
    // risk making the taskbar unclickable.
    if (hasRegion) {
      SetOwnTaskbarWindowRegionTai(taskbarWindow, nullptr);
    }
    return true;
  }
  // Fork addition: back from auto-hide with the reveal zone's region, which
  // has the island's bounds but square corners.
  if (TakeTaskbarRevealZoneAppliedTai(taskbarWindow)) {
    force = true;
  }
  // Fork addition: compared exactly, since a tolerance let a clip a pixel
  // short of the island stay. A rounded region's bounds are exactly the
  // rectangle it was made from.
  if (!force && hasOwnRegion && current.left == x1 && current.right == x2 &&
      current.bottom == wndH) {
    return true;
  }
  int cr = static_cast<int>(std::lround(cornerRadiusDip * scale));
  if (cr < 0) cr = 0;
  if (cr * 2 > x2 - x1) cr = (x2 - x1) / 2;
  if (cr * 2 > wndH) cr = wndH / 2;
  Wh_Log(L"[Clip] %p: %d to %d, for the island at %d to %d", taskbarWindow, x1,
         x2, clipHold->islandLeft, clipHold->islandRight);
  HRGN hRgn = (cr > 0) ? CreateRoundRectRgn(x1, 0, x2 + 1, wndH + 1,
                                            cr * 2, cr * 2)
                       : CreateRectRgn(x1, 0, x2, wndH);
  SetOwnTaskbarWindowRegionTai(taskbarWindow, hRgn);
  if (GetWindowRgnBox(taskbarWindow, regionBox) == ERROR) {
    SetRectEmpty(regionBox);
  }
  return true;
}
// Fork addition: a secondary taskbar could sit on screen with its XAML island
// window hidden, drawing nothing, and moving the mouse to the screen edge did
// not bring it back (the laptop taskbar that seemed to render "outside the
// visible area").
//
// Windows hides a taskbar's island while the taskbar is auto-hidden
// (TaskbarHost::SetAutoHide). A secondary taskbar being set up, when a monitor
// is connected or Explorer restarts, takes that from the primary taskbar's
// state instead of its own (TaskbarHost::Start_System calls
// TrayUI::GetAutoHideFlags), while the secondary taskbar itself starts out
// shown. So if the primary is auto-hidden at that moment, the new taskbar is
// shown but empty, and since it counts as shown, hovering does not unhide it.
// It recovers only once it has auto-hidden and come back, and "Taskbar
// auto-hide when maximized" puts that off until something is maximized there.
//
// Windows hides the island only after sliding the taskbar off its monitor, and
// shows it before sliding it back, so a hidden island on a taskbar that sits
// entirely on its monitor is always this state. It is shown the way
// TaskbarHost::SetAutoHide shows it: the island's IsVisible is nothing but the
// window's visibility, set with ShowWindow(SW_SHOWNA).
void RepairSecondaryTaskbarIslandTai(HWND taskbarWindow,
                                     std::wstring const& monitorName) {
  if (g_unloading || !taskbarWindow || !IsWindowVisible(taskbarWindow)) {
    return;
  }
  WCHAR className[64]{};
  if (!GetClassNameW(taskbarWindow, className, ARRAYSIZE(className)) ||
      _wcsicmp(className, L"Shell_SecondaryTrayWnd") != 0) {
    return;
  }
  BOOL cloaked = FALSE;
  if (SUCCEEDED(DwmGetWindowAttribute(taskbarWindow, DWMWA_CLOAKED, &cloaked,
                                      sizeof(cloaked))) &&
      cloaked) {
    return;
  }
  HWND island = FindWindowExW(
      taskbarWindow, nullptr,
      L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
  RECT windowRect{};
  if (!island || IsWindowVisible(island) ||
      !GetWindowRect(taskbarWindow, &windowRect) ||
      !IsTaskbarWindowOnItsMonitorTai(taskbarWindow, windowRect)) {
    return;
  }
  ShowWindow(island, SW_SHOWNA);
  WCHAR detail[160];
  swprintf_s(detail, ARRAYSIZE(detail),
             L"shown monitor=%s window=(%ld,%ld)-(%ld,%ld)",
             monitorName.c_str(), windowRect.left, windowRect.top,
             windowRect.right, windowRect.bottom);
  Wh_Log(L"[SecondaryTaskbarIsland] %s", detail);
  LogTaskbarEventToFileTai(L"SecondaryTaskbarIsland", detail);
}
// Clear the region on every taskbar window in this process, regardless of
// monitor. Used on unload so a clipped taskbar is never left behind if the
// final ApplyStyle pass does not reach the region update.
void ClearAllTaskbarWindowRegionsTai() {
  EnumWindows(
      [](HWND hWnd, LPARAM) -> BOOL {
        DWORD pid = 0;
        if (!GetWindowThreadProcessId(hWnd, &pid) ||
            pid != GetCurrentProcessId()) {
          return TRUE;
        }
        // Fork addition: see TaskbarRevealZoneTai. A region of Windows' stays.
        if (IsTaskbarWindowClassTai(hWnd) &&
            !RestoreTaskbarRevealZoneTai(hWnd)) {
          SetOwnTaskbarWindowRegionTai(hWnd, nullptr);
        }
        return TRUE;
      },
      0);
  ClearTaskbarRevealZonesTai();
}
// Fork addition: open the keyboard layout flyout -- the input switcher, shown
// by clicking the language indicator or pressing Win+Space -- above the
// language indicator on the island instead of at the right edge of the screen.
//
// InputSwitch.dll hosts that flyout inside explorer.exe, as a top-level
// Shell_InputSwitchTopLevelWindow driven from its own UI thread. It centres the
// window on an anchor rectangle from the tray, and that anchor is the tray at
// its stock position: this mod moves the tray with a composition Offset on
// SystemTrayFrameGrid, which XAML layout never sees. The window is only ever
// moved by FlyoutWindowHost::SetWindowPosition, a SetWindowPos without
// SWP_NOMOVE, so SetWindowPos_Hook re-centres it there, before it is drawn.
// Windows' choice of monitor and its Y above the taskbar are kept.
//
// That hook runs on the input switcher's thread, where the taskbar's XAML must
// not be touched, so ApplyStyle records where each monitor's indicator is drawn
// while it has the tray's target geometry in hand. Values are monitor-relative
// DIPs, already post island-scale, keyed by monitor device name.
static std::mutex g_languageIndicatorCentersMutex;
static std::unordered_map<std::wstring, float> g_languageIndicatorCentersXDip;
static bool IsLanguageIndicatorContentTai(winrt::hstring const& className) {
  return className == L"SystemTray.LanguageTextIconContent" ||
         className == L"SystemTray.LanguageImageIconContent";
}
// Depth-first search for the indicator's content, which is only the glyph,
// then up to the SystemTray.IconView that owns it, which is the whole button.
// Collapsed subtrees are skipped, so a hidden indicator counts as absent.
static FrameworkElement FindLanguageIndicatorTai(
    FrameworkElement const& systemTrayFrameGrid) {
  constexpr int kMaxDepth = 16;
  std::vector<std::pair<FrameworkElement, int>> pending;
  pending.emplace_back(systemTrayFrameGrid, 0);
  while (!pending.empty()) {
    auto [element, depth] = std::move(pending.back());
    pending.pop_back();
    if (element.Visibility() !=
        winrt::Windows::UI::Xaml::Visibility::Visible) {
      continue;
    }
    if (depth > 0 &&
        IsLanguageIndicatorContentTai(winrt::get_class_name(element))) {
      for (auto parent = Media::VisualTreeHelper::GetParent(element)
                             .try_as<FrameworkElement>();
           parent && parent != systemTrayFrameGrid;
           parent = Media::VisualTreeHelper::GetParent(parent)
                        .try_as<FrameworkElement>()) {
        if (winrt::get_class_name(parent) == L"SystemTray.IconView") {
          return parent;
        }
      }
      return element;
    }
    if (depth >= kMaxDepth) {
      continue;
    }
    const int childrenCount =
        Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = childrenCount - 1; i >= 0; i--) {
      if (auto child = Media::VisualTreeHelper::GetChild(element, i)
                           .try_as<FrameworkElement>()) {
        pending.emplace_back(std::move(child), depth + 1);
      }
    }
  }
  return nullptr;
}
// Grid-local coordinates never include SystemTrayFrameGrid's own composition
// transform, so replay the one ApplyStyle gives it: gridLeftScreenX is where
// the grid's left edge lands with the Offset the tray animation targets, and
// the island scale is applied about scaleCenterScreenX. ApplyStyle works both
// out for the layout in use, see GetTrayItemFrameTai.
static void RecordLanguageIndicatorCenterTai(
    std::wstring const& monitorName,
    FrameworkElement const& systemTrayFrameGrid,
    float gridLeftScreenX,
    float scaleCenterScreenX,
    float targetTaskbarIslandScale) {
  std::optional<float> centerXDip;
  if (!g_unloading) {
    try {
      if (auto indicator = FindLanguageIndicatorTai(systemTrayFrameGrid)) {
        const float width = static_cast<float>(indicator.ActualWidth());
        if (width > 0.0f) {
          const float localCenterX =
              indicator.TransformToVisual(systemTrayFrameGrid)
                  .TransformPoint({width / 2.0f, 0.0f})
                  .X;
          const float center = ApplyScaleToScreenX(
              gridLeftScreenX + localCenterX,
              scaleCenterScreenX,
              targetTaskbarIslandScale);
          if (std::isfinite(center)) {
            centerXDip = center;
          }
        }
      }
    } catch (...) {
      centerXDip.reset();
    }
  }
  std::lock_guard<std::mutex> lock(g_languageIndicatorCentersMutex);
  auto it = g_languageIndicatorCentersXDip.find(monitorName);
  if (!centerXDip) {
    if (it != g_languageIndicatorCentersXDip.end()) {
      g_languageIndicatorCentersXDip.erase(it);
      Wh_Log(L"[InputSwitch] %s: no language indicator", monitorName.c_str());
    }
    return;
  }
  if (it == g_languageIndicatorCentersXDip.end() ||
      std::abs(it->second - *centerXDip) > 0.5f) {
    g_languageIndicatorCentersXDip[monitorName] = *centerXDip;
    Wh_Log(L"[InputSwitch] %s: language indicator centre at %.2f DIP",
           monitorName.c_str(), *centerXDip);
  }
}
static bool TryGetLanguageIndicatorCenterXDipTai(
    std::wstring const& monitorName,
    float* centerXDip) {
  std::lock_guard<std::mutex> lock(g_languageIndicatorCentersMutex);
  auto it = g_languageIndicatorCentersXDip.find(monitorName);
  if (it == g_languageIndicatorCentersXDip.end()) {
    return false;
  }
  *centerXDip = it->second;
  return true;
}
static void ClearLanguageIndicatorCentersTai() {
  std::lock_guard<std::mutex> lock(g_languageIndicatorCentersMutex);
  g_languageIndicatorCentersXDip.clear();
}
// Returns the X that centres the flyout on the language indicator of the
// monitor Windows placed it on, clamped to that monitor's work area. Staying
// on Windows' monitor means this move never changes the flyout's DPI.
static int PlaceInputSwitchFlyoutXTai(HWND hWnd,
                                      int x,
                                      int y,
                                      int cx,
                                      int cy,
                                      UINT flags) {
  // FlyoutWindowHost::SetWindowPosition passes SWP_NOSIZE with a zero size;
  // FlyoutWindowHost::SetWindowSize has sized the window just before.
  if ((flags & SWP_NOSIZE) || cx <= 0 || cy <= 0) {
    RECT windowRect{};
    if (!GetWindowRect(hWnd, &windowRect)) {
      return x;
    }
    cx = windowRect.right - windowRect.left;
    cy = windowRect.bottom - windowRect.top;
  }
  if (cx <= 0 || cy <= 0) {
    return x;
  }
  const RECT proposedRect{x, y, x + cx, y + cy};
  HMONITOR monitor = MonitorFromRect(&proposedRect, MONITOR_DEFAULTTONEAREST);
  MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
  if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo)) {
    return x;
  }
  const std::wstring monitorName = GetMonitorName(monitor);
  PCWSTR anchor = L"language";
  float anchorCenterXDip = 0.0f;
  if (!TryGetLanguageIndicatorCenterXDipTai(monitorName, &anchorCenterXDip)) {
    // Secondary taskbars have no language indicator. Windows centres the
    // flyout on the whole stock tray, so centre it on the island's tray.
    TaskbarFlyoutStateSnapshot taskbarState;
    if (!TryGetTaskbarFlyoutStateSnapshot(monitorName, &taskbarState) ||
        taskbarState.lastRightMostEdgeTray <= 0 ||
        taskbarState.lastLeftMostEdgeTray >=
            static_cast<float>(taskbarState.lastRightMostEdgeTray)) {
      Wh_Log(L"[InputSwitch] No anchor recorded for monitor %s",
             monitorName.c_str());
      return x;
    }
    anchorCenterXDip =
        (taskbarState.lastLeftMostEdgeTray +
         static_cast<float>(taskbarState.lastRightMostEdgeTray)) /
        2.0f;
    anchor = L"tray";
  }
  UINT monitorDpiX = 96;
  UINT monitorDpiY = 96;
  if (FAILED(GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX,
                              &monitorDpiY)) ||
      monitorDpiX == 0) {
    monitorDpiX = 96;
  }
  const int anchorCenterX =
      monitorInfo.rcMonitor.left +
      static_cast<int>(std::lround(anchorCenterXDip * monitorDpiX / 96.0f));
  const RECT& workArea = monitorInfo.rcWork;
  const int newX = std::max(
      static_cast<int>(workArea.left),
      std::min(anchorCenterX - (cx / 2), static_cast<int>(workArea.right) - cx));
  Wh_Log(L"[InputSwitch] %s: anchor=%s centre=%d X %d -> %d (cx=%d)",
         monitorName.c_str(), anchor, anchorCenterX, x, newX, cx);
  LogInputSwitchPlacementToFileTai(monitorName.c_str(), anchor,
                                   anchorCenterXDip, monitorDpiX, x, newX, y,
                                   cx, cy);
  return newX;
}
// Fork addition: open the Notification Center -- the clock and calendar
// flyout -- beside the island's tray on every open, including the first one
// after Explorer starts.
//
// ShellExperienceHost draws that flyout, but Explorer places it. On every Show,
// CActionCenterExperienceManager in twinui.pcshell.dll calls PositionView,
// which takes the rect GetViewPosition computes -- right-anchored in the work
// area of the monitor the flyout was opened on -- and pushes it to the window,
// both directly and through ShellExperienceHost. The start button position
// dependency only corrects the window when Explorer uncloaks it, and only once
// its title reads "Notification Center". On the first open after Explorer
// starts, the window is uncloaked while still 1x1 and untitled, and only then
// moved to the screen edge, so that open stayed at the edge. Shifting the rect
// GetViewPosition returns sends every push to the spot the uncloak correction
// picks, so the two never disagree.
//
// twinui.pcshell.dll loads after this mod when Explorer starts, so the hook is
// then installed from a thread that waits for the module.
using CActionCenterExperienceManager_GetViewPosition_t =
    long(WINAPI*)(void* pThis, RECT* rect);
CActionCenterExperienceManager_GetViewPosition_t
    CActionCenterExperienceManager_GetViewPosition_Original;
// Mirrors the ShellExperienceHost branch of
// dependencies/patches/startbuttonposition_start_menu_position_code.cpp, which
// still runs at uncloak; keep the two in step. Only the horizontal position
// changes, as there, and the same cases are left alone: a flyout that does not
// hang from the top of its monitor (the y != 0 check there), and secondary
// monitors when it is moved on the main display only.
static void PlaceNotificationCenterViewRectTai(RECT* rect) {
  if (g_unloading ||
      !g_settings_startbuttonposition.MoveFlyoutNotificationCenter) {
    return;
  }
  // Until the flyout reports its size, the first open asks for a zero-width
  // rect at the monitor's edge. The next PositionView brings the width.
  const int cx = rect->right - rect->left;
  if (cx <= 0 || rect->bottom <= rect->top) {
    return;
  }
  HMONITOR monitor = MonitorFromRect(rect, MONITOR_DEFAULTTONEAREST);
  MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
  if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo)) {
    return;
  }
  if (rect->top != monitorInfo.rcMonitor.top) {
    return;
  }
  if (GetUserDefinedNotificationCenterPrimaryOnly() &&
      !(monitorInfo.dwFlags & MONITORINFOF_PRIMARY)) {
    return;
  }
  const std::wstring monitorName = GetMonitorName(monitor);
  TaskbarFlyoutStateSnapshot taskbarState;
  if (!TryGetTaskbarFlyoutStateSnapshot(monitorName, &taskbarState) ||
      taskbarState.lastRightMostEdgeTray <= 0 ||
      taskbarState.lastRootWidth <= 0.0f) {
    Wh_Log(L"[NotificationCenter] No tray recorded for monitor %s",
           monitorName.c_str());
    return;
  }
  UINT monitorDpiX = 96;
  UINT monitorDpiY = 96;
  if (FAILED(GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX,
                              &monitorDpiY)) ||
      monitorDpiX == 0) {
    monitorDpiX = 96;
  }
  const float dpiScale = monitorDpiX / 96.0f;
  const bool alignFlyoutInner = GetUserDefinedAlignFlyoutInner();
  const int flyoutInnerPaddingPx = GetFlyoutInnerPaddingPx(dpiScale);
  const float absRootWidth = taskbarState.lastRootWidth * dpiScale;
  int localX = static_cast<int>(
      taskbarState.lastRightMostEdgeTray * dpiScale -
      (alignFlyoutInner ? (cx - flyoutInnerPaddingPx) : (cx / 2.0f)));
  localX = std::max(0, std::min(localX, static_cast<int>(absRootWidth - cx)));
  const int x = monitorInfo.rcMonitor.left + localX;
  Wh_Log(L"[NotificationCenter] %s: X %ld -> %d (cx=%d)", monitorName.c_str(),
         rect->left, x, cx);
  LogNotificationCenterPlacementToFileTai(monitorName.c_str(), monitorDpiX,
                                          taskbarState.lastRightMostEdgeTray,
                                          *rect, x);
  OffsetRect(rect, x - rect->left, 0);
}
long WINAPI CActionCenterExperienceManager_GetViewPosition_Hook(void* pThis,
                                                                RECT* rect) {
  g_hookCallCounter++;
  const long result =
      CActionCenterExperienceManager_GetViewPosition_Original(pThis, rect);
  if (SUCCEEDED(result) && rect) {
    try {
      PlaceNotificationCenterViewRectTai(rect);
    } catch (...) {
      // Keep Windows' rect: an exception must not unwind into Explorer.
    }
  }
  g_hookCallCounter--;
  return result;
}
// Fork addition: open the Start menu on the monitor in use when it is opened
// other than with a taskbar's Start button (the Win key, Ctrl+Esc).
//
// XamlLauncher::ShowStartView calls AdjustMonitorConnectedIfNeeded for those,
// which moves the launcher to the primary monitor unless it is there already,
// so the Win key always opened Start on the main display. A Start button click
// skips that call; the launcher was moved to the clicked taskbar's monitor
// beforehand, with ConnectToMonitor(HWND, POINT). Doing the same with the
// monitor in use has Windows lay the Start menu, and the Search pane that
// opens with it, out on that monitor itself; moving the laid-out window
// afterwards draws it part-way across the wrong monitor.
//
// ConnectToMonitor returns false when the launcher is on that monitor already,
// so its result is not a failure.
using ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_t =
    HRESULT(WINAPI*)(void* pThis);
static ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_t
    ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original = nullptr;
using ImmersiveMonitorHelper_ConnectToMonitor_t =
    bool(WINAPI*)(void* pThis, HWND window, POINT point);
static ImmersiveMonitorHelper_ConnectToMonitor_t
    ImmersiveMonitorHelper_ConnectToMonitor_Original = nullptr;
// The monitor of the window being worked in; or, when that is the desktop or a
// taskbar, which belong to no one monitor, the monitor under the mouse.
static HMONITOR GetMonitorInUseTai() {
  if (HWND foreground = GetForegroundWindow()) {
    HWND root = GetAncestor(foreground, GA_ROOTOWNER);
    WCHAR className[64]{};
    if (!root || !GetClassNameW(root, className, ARRAYSIZE(className)) ||
        (_wcsicmp(className, L"Progman") != 0 &&
         _wcsicmp(className, L"WorkerW") != 0 &&
         !IsTaskbarWindowClassTai(root))) {
      if (HMONITOR monitor =
              MonitorFromWindow(foreground, MONITOR_DEFAULTTONULL)) {
        return monitor;
      }
    }
  }
  POINT cursor{};
  return GetCursorPos(&cursor)
             ? MonitorFromPoint(cursor, MONITOR_DEFAULTTONULL)
             : nullptr;
}
static bool MonitorHasTaskbarTai(HMONITOR monitor) {
  struct Context {
    HMONITOR monitor;
    bool found;
  } context{monitor, false};
  EnumWindows(
      [](HWND hWnd, LPARAM lParam) -> BOOL {
        auto* context = reinterpret_cast<Context*>(lParam);
        DWORD pid = 0;
        if (GetWindowThreadProcessId(hWnd, &pid) &&
            pid == GetCurrentProcessId() && IsTaskbarWindowClassTai(hWnd) &&
            GetTaskbarMonitorTai(hWnd) == context->monitor) {
          context->found = true;
          return FALSE;
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&context));
  return context.found;
}
HRESULT WINAPI ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Hook(
    void* pThis) {
  if (!g_unloading && ImmersiveMonitorHelper_ConnectToMonitor_Original &&
      Wh_GetIntSetting(L"Flyouts.StartMenuOnActiveMonitor")) {
    HMONITOR monitor = GetMonitorInUseTai();
    MONITORINFOEXW monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (monitor && MonitorHasTaskbarTai(monitor) &&
        GetMonitorInfoW(monitor, &monitorInfo)) {
      const RECT& bounds = monitorInfo.rcMonitor;
      const POINT center{(bounds.left + bounds.right) / 2,
                         (bounds.top + bounds.bottom) / 2};
      ImmersiveMonitorHelper_ConnectToMonitor_Original(pThis, nullptr, center);
      Wh_Log(L"[StartMenu] opening on the monitor in use: %s",
             monitorInfo.szDevice);
      return S_OK;
    }
  }
  return ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original(pThis);
}
static bool HookStartMenuMonitorTai(HMODULE twinuiPcshellModule) {
  WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
      {{LR"(public: bool __cdecl ImmersiveMonitorHelper::ConnectToMonitor(struct HWND__ *,struct tagPOINT))"},
       &ImmersiveMonitorHelper_ConnectToMonitor_Original},
      {{LR"(public: long __cdecl ImmersiveMonitorHelper::AdjustMonitorConnectedIfNeeded(void))"},
       &ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original,
       ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Hook},
  };
  const bool hooked = HookSymbolsTai(
      twinuiPcshellModule, twinuiPcshellHooks, ARRAYSIZE(twinuiPcshellHooks));
  Wh_Log(L"[StartMenu] monitor hook %s", hooked ? L"set" : L"unavailable");
  return hooked;
}
// Fork addition: Task View's desktop previews open above the taskbar on every
// monitor.
//
// Hovering Task View opens the previews anchored to the Task View button:
// VirtualDesktopSwitcherHost::PositionVirtualDesktopSwitcher asks
// TaskbarLayout::GetShellViewButtonBoundsInRawPixels for the button's rect on
// screen (ShellView 3; Search asks for 1) and anchors the previews to its
// middle. The taskbar reports that rect when the button moves within the
// taskbar, as it does on a centred taskbar whenever a window opens or closes,
// and works out its screen position at that moment, from where the taskbar
// window is (TaskbarModel::SetShellViewButtonBounds in taskbar.dll). An
// auto-hidden taskbar is parked off its monitor but for 2 px, so a button that
// moved meanwhile was recorded a taskbar's height too low, below the screen's
// edge. The previews then opened at the very bottom of the screen, over the
// taskbar, until the button moved again while the taskbar was shown. Seen on a
// secondary monitor, whose taskbar stays hidden while the main one is used.
//
// So while the taskbar is all on its monitor, as it is when the previews open
// over it, a recorded rect that lies off it is moved onto the taskbar's
// middle, keeping its size and horizontal place. While the taskbar is hidden
// or sliding, Windows' rect is kept.
using TaskbarLayout_GetShellViewButtonBoundsInRawPixels_t =
    void**(WINAPI*)(void const* pThis,
                    void** result,
                    unsigned __int64 monitor,
                    int const* shellView);
static TaskbarLayout_GetShellViewButtonBoundsInRawPixels_t
    TaskbarLayout_GetShellViewButtonBoundsInRawPixels_Original = nullptr;
constexpr int kShellViewTaskViewTai = 3;
// Moves a Task View button rect that was recorded while its taskbar was parked
// off its monitor onto the taskbar. Returns whether it moved it. The monitor is
// the taskbar's, as taskbar.dll reported it (TaskbarHost::UpdateMonitorHandle).
static bool PlaceTaskViewButtonRectTai(winrt::Windows::Foundation::Rect& rect,
                                       HMONITOR monitor) {
  // The rects are in raw pixels, and so is everything here, whatever the
  // calling thread's DPI awareness.
  struct ThreadDpiAwarenessScopeTai {
    DPI_AWARENESS_CONTEXT previous = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    ~ThreadDpiAwarenessScopeTai() {
      if (previous) {
        SetThreadDpiAwarenessContext(previous);
      }
    }
  } threadDpiAwarenessScope;
  MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
  if (rect.Width <= 0 || rect.Height <= 0 || !monitor ||
      !GetMonitorInfoW(monitor, &monitorInfo)) {
    return false;
  }
  const std::wstring monitorName = GetMonitorName(monitor);
  HWND taskbarWindow = FindTaskbarWindowForMonitorTai(monitorName);
  RECT windowRect{};
  if (!taskbarWindow || !GetWindowRect(taskbarWindow, &windowRect)) {
    return false;
  }
  const float centerY = rect.Y + rect.Height / 2;
  const bool onTaskbar =
      centerY >= windowRect.top && centerY < windowRect.bottom;
  const bool shown = IsTaskbarWindowOnItsMonitorTai(taskbarWindow, windowRect);
  // Only a taskbar along the top or bottom edge slides up or down to hide.
  const bool horizontal = windowRect.right - windowRect.left >
                          windowRect.bottom - windowRect.top;
  Wh_Log(L"[TaskView] %s: button recorded at y %.0f-%.0f, taskbar at %ld-%ld%s",
         monitorName.c_str(), rect.Y, rect.Y + rect.Height, windowRect.top,
         windowRect.bottom, shown ? L"" : L" (not all on its monitor)");
  if (onTaskbar || !shown || !horizontal) {
    return false;
  }
  const float y =
      (windowRect.top + windowRect.bottom) / 2.0f - rect.Height / 2;
  Wh_Log(L"[TaskView] %s: that's off the taskbar, moved to y %.0f",
         monitorName.c_str(), y);
  rect.Y = y;
  return true;
}
void** WINAPI TaskbarLayout_GetShellViewButtonBoundsInRawPixels_Hook(
    void const* pThis,
    void** result,
    unsigned __int64 monitor,
    int const* shellView) {
  g_hookCallCounter++;
  void** returned = TaskbarLayout_GetShellViewButtonBoundsInRawPixels_Original(
      pThis, result, monitor, shellView);
  if (!g_unloading && result && *result && shellView &&
      *shellView == kShellViewTaskViewTai) {
    try {
      using winrt::Windows::Foundation::IReference;
      using winrt::Windows::Foundation::Rect;
      IReference<Rect> bounds{nullptr};
      winrt::copy_from_abi(bounds, *result);
      Rect rect = bounds.Value();
      if (PlaceTaskViewButtonRectTai(
              rect, reinterpret_cast<HMONITOR>(
                        static_cast<ULONG_PTR>(monitor)))) {
        auto placed = winrt::box_value(rect).as<IReference<Rect>>();
        // The caller gets the moved rect in place of Windows' own.
        static_cast<::IUnknown*>(*result)->Release();
        *result = winrt::detach_abi(placed);
      }
    } catch (...) {
      // Keep Windows' rect: an exception must not unwind into Explorer.
    }
  }
  g_hookCallCounter--;
  return returned;
}
static bool HookTaskViewButtonBoundsTai(HMODULE twinuiPcshellModule) {
  WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
      {{LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarLayout<struct winrt::WindowsUdk::UI::Shell::ITaskbarLayout>::GetShellViewButtonBoundsInRawPixels(unsigned __int64,enum winrt::WindowsUdk::UI::Shell::ShellView const &)const )"},
       &TaskbarLayout_GetShellViewButtonBoundsInRawPixels_Original,
       TaskbarLayout_GetShellViewButtonBoundsInRawPixels_Hook},
  };
  const bool hooked = HookSymbolsTai(
      twinuiPcshellModule, twinuiPcshellHooks, ARRAYSIZE(twinuiPcshellHooks));
  Wh_Log(L"[TaskView] button bounds hook %s", hooked ? L"set" : L"unavailable");
  return hooked;
}
static bool HookNotificationCenterViewPositionTai(HMODULE twinuiPcshellModule) {
  WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
      {{LR"(private: long __cdecl CActionCenterExperienceManager::GetViewPosition(struct tagRECT &))"},
       &CActionCenterExperienceManager_GetViewPosition_Original,
       CActionCenterExperienceManager_GetViewPosition_Hook},
  };
  const bool hooked = HookSymbolsTai(
      twinuiPcshellModule, twinuiPcshellHooks, ARRAYSIZE(twinuiPcshellHooks));
  Wh_Log(L"[NotificationCenter] GetViewPosition hook %s",
         hooked ? L"set" : L"unavailable");
  // Fork additions: see ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Hook
  // and TaskbarLayout_GetShellViewButtonBoundsInRawPixels_Hook. Hooked
  // separately so that any of them can be missing on a Windows build.
  const bool startMenuHooked = HookStartMenuMonitorTai(twinuiPcshellModule);
  const bool taskViewHooked = HookTaskViewButtonBoundsTai(twinuiPcshellModule);
  return hooked || startMenuHooked || taskViewHooked;
}
// A Win32 thread and event rather than std::thread: a std::thread still
// joinable when this DLL's globals are destroyed at process exit would
// terminate Explorer.
static HANDLE g_notificationCenterHookWaitThread = nullptr;
static HANDLE g_notificationCenterHookWaitStopEvent = nullptr;
static bool g_notificationCenterHookPending = false;
static DWORD WINAPI NotificationCenterHookWaitThreadTai(LPVOID) {
  constexpr DWORD kPollIntervalMs = 250;
  constexpr ULONGLONG kGiveUpAfterMs = 2 * 60 * 1000;
  const ULONGLONG deadline = GetTickCount64() + kGiveUpAfterMs;
  do {
    if (HMODULE module = GetModuleHandleW(L"twinui.pcshell.dll")) {
      // The first time, the symbols can take a while to download.
      // StopNotificationCenterHookWaitTai waits for this thread, so the hook
      // is never applied during unload.
      if (HookNotificationCenterViewPositionTai(module) &&
          WaitForSingleObject(g_notificationCenterHookWaitStopEvent, 0) ==
              WAIT_TIMEOUT) {
        Wh_ApplyHookOperations();
      }
      return 0;
    }
    if (GetTickCount64() >= deadline) {
      Wh_Log(L"[NotificationCenter] twinui.pcshell.dll never loaded");
      return 0;
    }
  } while (WaitForSingleObject(g_notificationCenterHookWaitStopEvent,
                               kPollIntervalMs) == WAIT_TIMEOUT);
  return 0;
}
// Wh_ModInit: hooks at once when the mod loads into a running Explorer, as
// after compiling or enabling it; otherwise leaves the hook to the wait thread.
static void HookNotificationCenterViewPositionIfLoadedTai() {
  HMODULE module = GetModuleHandleW(L"twinui.pcshell.dll");
  g_notificationCenterHookPending = !module;
  if (module) {
    HookNotificationCenterViewPositionTai(module);
  }
}
// Wh_ModAfterInit.
static void StartNotificationCenterHookWaitTai() {
  if (!g_notificationCenterHookPending || g_notificationCenterHookWaitThread) {
    return;
  }
  g_notificationCenterHookWaitStopEvent =
      CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_notificationCenterHookWaitStopEvent) {
    return;
  }
  g_notificationCenterHookWaitThread = CreateThread(
      nullptr, 0, NotificationCenterHookWaitThreadTai, nullptr, 0, nullptr);
  if (!g_notificationCenterHookWaitThread) {
    Wh_Log(L"[NotificationCenter] Failed to start the hook wait thread");
    CloseHandle(g_notificationCenterHookWaitStopEvent);
    g_notificationCenterHookWaitStopEvent = nullptr;
  }
}
// Wh_ModBeforeUninit.
static void StopNotificationCenterHookWaitTai() {
  if (g_notificationCenterHookWaitStopEvent) {
    SetEvent(g_notificationCenterHookWaitStopEvent);
  }
  if (g_notificationCenterHookWaitThread) {
    WaitForSingleObject(g_notificationCenterHookWaitThread, INFINITE);
    CloseHandle(g_notificationCenterHookWaitThread);
    g_notificationCenterHookWaitThread = nullptr;
  }
  if (g_notificationCenterHookWaitStopEvent) {
    CloseHandle(g_notificationCenterHookWaitStopEvent);
    g_notificationCenterHookWaitStopEvent = nullptr;
  }
}
// Fork addition: rebuilds the taskbars' WindhawkBlur after one of Explorer's
// own XAML popups closes: the Task View button's desktops flyout, the desktop
// switch indicator and the others shown in an XamlExplorerHostIslandWindow.
// Seen with the desktops flyout on a second monitor while the main taskbar was
// auto-hidden: as the flyout closed, DWM gave that monitor's taskbar blur
// black instead of the desktop behind it, and the blur kept it, so the bar
// showed the blur's flat colour for black (#202020 with dark settings) until
// something redrew the screen, like the main taskbar coming back or a
// screenshot. A new backdrop brush gets a new backdrop (see
// RebuildWindhawkBlurBackdropsTai). Done a few times over the next second, in
// case the popup's window goes away a little after it hides. A WinEvent hook
// on a thread of its own, which pumps the messages the hook is called from and
// is stopped before the mod unloads. A Win32 thread for the reason given at
// g_notificationCenterHookWaitThread.
static HANDLE g_explorerPopupWatcherThreadTai = nullptr;
static DWORD g_explorerPopupWatcherThreadIdTai = 0;
// The watcher thread's own state.
static std::vector<HWND> g_shownExplorerPopupsTai;
static ULONGLONG g_backdropRebuildFromMsTai = 0;
static size_t g_backdropRebuildPassTai = 0;
static UINT_PTR g_backdropRebuildTimerTai = 0;
// From the moment the popup hid.
constexpr UINT kBackdropRebuildDelaysMsTai[] = {60, 250, 800};
constexpr size_t kMaxShownExplorerPopupsTai = 32;
static void ScheduleBackdropRebuildPassTai();
static void CALLBACK BackdropRebuildTimerProcTai(HWND,
                                                 UINT,
                                                 UINT_PTR timerId,
                                                 DWORD) {
  KillTimer(nullptr, timerId);
  // A WM_TIMER already queued for a timer that was replaced since.
  if (timerId != g_backdropRebuildTimerTai) {
    return;
  }
  g_backdropRebuildTimerTai = 0;
  if (g_unloading) {
    return;
  }
  size_t pass = ++g_backdropRebuildPassTai;
  HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
  if (hTaskbarWnd && IsWindow(hTaskbarWnd)) {
    RunFromWindowThread(
        hTaskbarWnd,
        [](void* param) {
          const size_t rebuilt = RebuildWindhawkBlurBackdropsTai();
          if (rebuilt) {
            Wh_Log(L"[Backdrop] An Explorer popup closed: rebuilt %zu taskbar "
                   L"blur(s), pass %zu of %zu",
                   rebuilt, *static_cast<size_t*>(param),
                   ARRAYSIZE(kBackdropRebuildDelaysMsTai));
          }
        },
        &pass);
  }
  ScheduleBackdropRebuildPassTai();
}
static void ScheduleBackdropRebuildPassTai() {
  if (g_backdropRebuildTimerTai) {
    KillTimer(nullptr, g_backdropRebuildTimerTai);
    g_backdropRebuildTimerTai = 0;
  }
  if (g_unloading ||
      g_backdropRebuildPassTai >= ARRAYSIZE(kBackdropRebuildDelaysMsTai)) {
    return;
  }
  const ULONGLONG dueMs = g_backdropRebuildFromMsTai +
                          kBackdropRebuildDelaysMsTai[g_backdropRebuildPassTai];
  const ULONGLONG nowMs = GetTickCount64();
  g_backdropRebuildTimerTai = SetTimer(
      nullptr, 0,
      dueMs > nowMs ? static_cast<UINT>(dueMs - nowMs) : USER_TIMER_MINIMUM,
      BackdropRebuildTimerProcTai);
}
static void CALLBACK ExplorerPopupWinEventProcTai(HWINEVENTHOOK,
                                                  DWORD event,
                                                  HWND hwnd,
                                                  LONG idObject,
                                                  LONG idChild,
                                                  DWORD,
                                                  DWORD) {
  if (g_unloading || !hwnd || idObject != OBJID_WINDOW ||
      idChild != CHILDID_SELF) {
    return;
  }
  auto& shown = g_shownExplorerPopupsTai;
  const auto it = std::find(shown.begin(), shown.end(), hwnd);
  if (event == EVENT_OBJECT_SHOW) {
    // The class is read while the window still exists: by the time a hide
    // or destroy event arrives here, the window can be gone.
    WCHAR className[64];
    if (it == shown.end() &&
        GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
        wcscmp(className, L"XamlExplorerHostIslandWindow") == 0) {
      if (shown.size() >= kMaxShownExplorerPopupsTai) {
        shown.erase(shown.begin());
      }
      shown.push_back(hwnd);
    }
    return;
  }
  // EVENT_OBJECT_HIDE or EVENT_OBJECT_DESTROY.
  if (it == shown.end()) {
    return;
  }
  shown.erase(it);
  g_backdropRebuildFromMsTai = GetTickCount64();
  g_backdropRebuildPassTai = 0;
  ScheduleBackdropRebuildPassTai();
}
static DWORD WINAPI ExplorerPopupWatcherThreadTai(LPVOID) {
  MSG msg;
  // Makes the message queue, so StopExplorerPopupWatcherTai can post to it.
  PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
  // EVENT_OBJECT_DESTROY, EVENT_OBJECT_SHOW and EVENT_OBJECT_HIDE, for
  // Explorer's own windows only.
  HWINEVENTHOOK hook = SetWinEventHook(
      EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr,
      ExplorerPopupWinEventProcTai, GetCurrentProcessId(), 0,
      WINEVENT_OUTOFCONTEXT);
  if (!hook) {
    Wh_Log(L"[Backdrop] Failed to watch Explorer's popups: %lu",
           GetLastError());
  }
  while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
    DispatchMessageW(&msg);
  }
  if (g_backdropRebuildTimerTai) {
    KillTimer(nullptr, g_backdropRebuildTimerTai);
    g_backdropRebuildTimerTai = 0;
  }
  if (hook) {
    UnhookWinEvent(hook);
  }
  g_shownExplorerPopupsTai.clear();
  return 0;
}
// Wh_ModAfterInit.
static void StartExplorerPopupWatcherTai() {
  if (g_explorerPopupWatcherThreadTai) {
    return;
  }
  g_explorerPopupWatcherThreadTai =
      CreateThread(nullptr, 0, ExplorerPopupWatcherThreadTai, nullptr, 0,
                   &g_explorerPopupWatcherThreadIdTai);
  if (!g_explorerPopupWatcherThreadTai) {
    Wh_Log(L"[Backdrop] Failed to start the popup watcher: %lu",
           GetLastError());
  }
}
// Wh_ModBeforeUninit and Wh_ModUninit. Retries the quit message until the
// thread has its message queue, or has ended.
static void StopExplorerPopupWatcherTai() {
  if (!g_explorerPopupWatcherThreadTai) {
    return;
  }
  while (!PostThreadMessageW(g_explorerPopupWatcherThreadIdTai, WM_QUIT, 0,
                             0) &&
         WaitForSingleObject(g_explorerPopupWatcherThreadTai, 10) ==
             WAIT_TIMEOUT) {
  }
  WaitForSingleObject(g_explorerPopupWatcherThreadTai, INFINITE);
  CloseHandle(g_explorerPopupWatcherThreadTai);
  g_explorerPopupWatcherThreadTai = nullptr;
  g_explorerPopupWatcherThreadIdTai = 0;
}
// Fork addition: open the taskbar's right-click menus at the island instead of
// at the edges of the screen -- the clock's and the system tray icons'
// (network, volume, battery, language and the rest) at its right end, the
// Start button's at its left end.
//
// Tray icons: SystemTray.dll shows their menus through
// ContextMenuPositionHelper. With the feature set current builds ship,
// ShowContextMenuFlyout opens the MenuFlyout at a point from GetShowPosition:
// ContextMenuMargin in from the taskbar root's top-right corner, whichever
// icon was clicked. XAML puts the menu's top-left corner on that point and
// flips it to the point's left or top on an axis where it does not fit
// (measured on this build, not documented). At the corner the menu flips above
// and to the left, next to where the tray ends on a stock taskbar -- except a
// one-item menu, which fits under the point and covers the taskbar. The
// GetShowPosition hook moves the point left by as much as the Notification
// Center and Quick Settings move, and once the menu has opened, the menu's
// Opened handler (PositionContextMenuPopup) puts its bottom-right corner on the
// point, where it would open to the right of it. Builds that centre the menu on
// its icon instead (AlignContextMenuPopup) never call GetShowPosition, and XAML
// already sees the icon where the island draws it, so those menus are left
// alone.
//
// Start button: with MoveFlyoutStartMenu on, the start button position
// dependency reports a left-aligned taskbar while this menu opens, so
// ShowStartButtonContextMenuAsync opens it TopEdgeAlignedLeft at
// GetLeadingStartFlyoutPosition, a margin in from the taskbar frame's top-left
// corner -- the left edge of the screen. The hook moves the point right by as
// much as the Start and Search menus move.
//
// Both keep Windows' place relative to the flyouts beside them, inside the
// island whatever AlignFlyoutInner says, as Windows keeps them inside the
// taskbar.
// The hooks only get XAML elements, so ApplyStyle records which monitor each
// taskbar's XamlRoot is on. Keyed by the XamlRoot's COM identity, which is
// compared and never dereferenced.
static std::mutex g_xamlRootMonitorNamesMutexTai;
static std::unordered_map<void*, std::wstring> g_xamlRootMonitorNamesTai;
static void* GetComIdentityTai(winrt::Windows::Foundation::IInspectable const& object) {
  return winrt::get_abi(object.as<winrt::Windows::Foundation::IUnknown>());
}
static void RecordXamlRootMonitorTai(FrameworkElement const& xamlRootContent,
                                     std::wstring const& monitorName) {
  void* identity = nullptr;
  try {
    if (auto xamlRoot = xamlRootContent.XamlRoot()) {
      identity = GetComIdentityTai(xamlRoot);
    }
  } catch (...) {
    // Never let the record fail an ApplyStyle pass.
  }
  if (!identity) {
    return;
  }
  std::lock_guard<std::mutex> lock(g_xamlRootMonitorNamesMutexTai);
  auto [it, inserted] = g_xamlRootMonitorNamesTai.try_emplace(identity, monitorName);
  if (!inserted && it->second != monitorName) {
    it->second = monitorName;
  }
}
static bool TryGetXamlRootMonitorTai(XamlRoot const& xamlRoot,
                                     std::wstring* monitorName) {
  void* identity = GetComIdentityTai(xamlRoot);
  std::lock_guard<std::mutex> lock(g_xamlRootMonitorNamesMutexTai);
  auto it = g_xamlRootMonitorNamesTai.find(identity);
  if (it == g_xamlRootMonitorNamesTai.end()) {
    return false;
  }
  *monitorName = it->second;
  return true;
}
// WindowsUdk.UI.Shell.TaskbarLocation.
constexpr int kTaskbarLocationTopTai = 1;
constexpr int kTaskbarLocationBottomTai = 3;
// Monitor, DPI-scaled flyout inner padding and island geometry for the taskbar
// that owns xamlRoot.
struct ContextMenuTaskbarTai {
  std::wstring monitorName;
  TaskbarFlyoutStateSnapshot state;
  float innerPaddingDip;
};
static bool TryGetContextMenuTaskbarTai(XamlRoot const& xamlRoot,
                                        ContextMenuTaskbarTai* taskbar) {
  if (!xamlRoot || !TryGetXamlRootMonitorTai(xamlRoot, &taskbar->monitorName) ||
      !TryGetTaskbarFlyoutStateSnapshot(taskbar->monitorName, &taskbar->state)) {
    return false;
  }
  float rasterizationScale = static_cast<float>(xamlRoot.RasterizationScale());
  if (!(rasterizationScale > 0.0f)) {
    rasterizationScale = 1.0f;
  }
  taskbar->innerPaddingDip =
      GetFlyoutInnerPaddingPx(rasterizationScale) / rasterizationScale;
  return true;
}
// Handed from the GetShowPosition hook to the PositionContextMenuPopup hook for
// the menu being opened on this thread. Values are root DIPs. Trivial members
// only, as it is thread_local.
struct TrayContextMenuPlacementTai {
  bool pending;
  void* grid;  // The icon's Grid, compared never dereferenced.
  ULONGLONG tick;
  float rootWidth;
  float margin;
  float anchorX;  // Where the menu's right edge goes.
  float anchorY;  // Where its bottom goes, or its top under a top taskbar.
  bool above;
  int trayRight;
  WCHAR monitorName[CCHDEVICENAME];
};
static thread_local TrayContextMenuPlacementTai g_trayContextMenuPlacementTai;
static void MoveTrayContextMenuAnchorTai(winrt::Windows::Foundation::Point& position,
                                         int taskbarLocation,
                                         double margin,
                                         Controls::Grid const& grid,
                                         double rootWidth) {
  auto& placement = g_trayContextMenuPlacementTai;
  placement.pending = false;
  if (g_unloading ||
      (taskbarLocation != kTaskbarLocationTopTai &&
       taskbarLocation != kTaskbarLocationBottomTai) ||
      Wh_GetIntSetting(L"Flyouts.MoveTrayContextMenus") == 0) {
    return;
  }
  ContextMenuTaskbarTai taskbar;
  if (!TryGetContextMenuTaskbarTai(grid.XamlRoot(), &taskbar)) {
    return;
  }
  if (taskbar.state.lastRightMostEdgeTray <= 0) {
    Wh_Log(L"[TrayContextMenu] No tray recorded for monitor %s",
           taskbar.monitorName.c_str());
    return;
  }
  // The point is relative to the grid. Move it only when it is the root's
  // corner described above; a point Windows derives some other way is kept.
  const auto gridOrigin =
      grid.TransformToVisual(nullptr).TransformPoint({0.0f, 0.0f});
  const float windowsAnchorX = gridOrigin.X + position.X;
  const float cornerX = static_cast<float>(rootWidth - margin);
  if (std::abs(windowsAnchorX - cornerX) > 1.0f) {
    Wh_Log(L"[TrayContextMenu] %s: anchor %.2f is not the corner %.2f",
           taskbar.monitorName.c_str(), windowsAnchorX, cornerX);
    return;
  }
  // As far as PlaceNotificationCenterViewRectTai moves the Notification Center
  // with AlignFlyoutInner on, and never past Windows' own corner.
  const float shift =
      std::min(0.0f, taskbar.state.lastRightMostEdgeTray +
                         taskbar.innerPaddingDip - static_cast<float>(rootWidth));
  position.X += shift;
  placement.pending = true;
  placement.grid = winrt::get_abi(grid);
  placement.tick = GetTickCount64();
  placement.rootWidth = static_cast<float>(rootWidth);
  placement.margin = static_cast<float>(margin);
  placement.anchorX = cornerX + shift;
  placement.anchorY = gridOrigin.Y + position.Y;
  placement.above = taskbarLocation == kTaskbarLocationBottomTai;
  placement.trayRight = taskbar.state.lastRightMostEdgeTray;
  wcsncpy_s(placement.monitorName, taskbar.monitorName.c_str(), _TRUNCATE);
  Wh_Log(L"[TrayContextMenu] %s: anchor %.2f -> %.2f",
         taskbar.monitorName.c_str(), cornerX, placement.anchorX);
  LogContextMenuPlacementToFileTai(
      L"TrayContextMenu", L"anchor", placement.monitorName, placement.trayRight,
      placement.rootWidth, placement.margin, 0.0f, 0.0f, cornerX,
      placement.anchorY, placement.anchorX, placement.anchorY);
}
// XAML put a corner of the menu on the point, so wherever it landed is within
// one menu size of the target. An offset further out is not the menu's
// position; it is logged and left alone.
static bool ShouldSettleContextMenuOffsetTai(float placed,
                                             float target,
                                             float menuSize) {
  const float error = std::abs(placed - target);
  return error > 0.5f && error <= menuSize + 1.0f;
}
static void SettleTrayContextMenuTai(Controls::Primitives::Popup const& popup,
                                     Controls::Grid const& grid) {
  auto& placement = g_trayContextMenuPlacementTai;
  if (!placement.pending) {
    return;
  }
  placement.pending = false;
  constexpr ULONGLONG kPlacementTtlMs = 10000;
  if (g_unloading || placement.grid != winrt::get_abi(grid) ||
      GetTickCount64() - placement.tick > kPlacementTtlMs) {
    return;
  }
  auto menu = popup.Child().try_as<FrameworkElement>();
  if (!menu) {
    return;
  }
  const float menuWidth = static_cast<float>(menu.ActualWidth());
  const float menuHeight = static_cast<float>(menu.ActualHeight());
  if (!(menuWidth > 0.0f) || !(menuHeight > 0.0f)) {
    return;
  }
  // The menu's right edge on the point, kept in the root with the margin
  // Windows' AlignContextMenuPopup keeps; its bottom on the point, or its top
  // under a top taskbar.
  const float left = std::max(
      placement.margin,
      std::min(placement.anchorX - menuWidth,
               placement.rootWidth - placement.margin - menuWidth));
  const float top =
      placement.above ? placement.anchorY - menuHeight : placement.anchorY;
  const float placedLeft = static_cast<float>(popup.HorizontalOffset());
  const float placedTop = static_cast<float>(popup.VerticalOffset());
  const bool moveX = ShouldSettleContextMenuOffsetTai(placedLeft, left, menuWidth);
  const bool moveY = ShouldSettleContextMenuOffsetTai(placedTop, top, menuHeight);
  if (moveX) {
    popup.HorizontalOffset(left);
  }
  if (moveY) {
    popup.VerticalOffset(top);
  }
  Wh_Log(L"[TrayContextMenu] %s: opened at (%.2f,%.2f), %.2fx%.2f, now (%.2f,%.2f)",
         placement.monitorName, placedLeft, placedTop, menuWidth, menuHeight,
         moveX ? left : placedLeft, moveY ? top : placedTop);
  LogContextMenuPlacementToFileTai(
      L"TrayContextMenu", (moveX || moveY) ? L"moved" : L"kept",
      placement.monitorName, placement.trayRight, placement.rootWidth,
      placement.margin, menuWidth, menuHeight, placedLeft, placedTop,
      moveX ? left : placedLeft, moveY ? top : placedTop);
}
// The Point is returned through a hidden pointer, as MSVC does for a class with
// constructors, so it is spelled out as the first argument.
using ContextMenuPositionHelper_GetShowPosition_t =
    winrt::Windows::Foundation::Point*(WINAPI*)(
        winrt::Windows::Foundation::Point* result,
        int taskbarLocation,
        double margin,
        void* grid,  // Grid const&
        double rootWidth,
        double rootHeight);
ContextMenuPositionHelper_GetShowPosition_t
    ContextMenuPositionHelper_GetShowPosition_Original;
winrt::Windows::Foundation::Point* WINAPI
ContextMenuPositionHelper_GetShowPosition_Hook(
    winrt::Windows::Foundation::Point* result,
    int taskbarLocation,
    double margin,
    void* grid,
    double rootWidth,
    double rootHeight) {
  g_hookCallCounter++;
  auto* position = ContextMenuPositionHelper_GetShowPosition_Original(
      result, taskbarLocation, margin, grid, rootWidth, rootHeight);
  if (position && grid) {
    try {
      MoveTrayContextMenuAnchorTai(
          *position, taskbarLocation, margin,
          *static_cast<Controls::Grid const*>(grid), rootWidth);
    } catch (...) {
      // Keep Windows' point: an exception must not unwind into Explorer.
      g_trayContextMenuPlacementTai.pending = false;
    }
  }
  g_hookCallCounter--;
  return position;
}
// The last argument is not used by current builds.
using ContextMenuPositionHelper_PositionContextMenuPopup_t =
    void(WINAPI*)(void* popup,  // Popup const&
                  void* grid,   // Grid const&
                  double margin,
                  int taskbarLocation,
                  double extra);
ContextMenuPositionHelper_PositionContextMenuPopup_t
    ContextMenuPositionHelper_PositionContextMenuPopup_Original;
void WINAPI ContextMenuPositionHelper_PositionContextMenuPopup_Hook(
    void* popup,
    void* grid,
    double margin,
    int taskbarLocation,
    double extra) {
  g_hookCallCounter++;
  ContextMenuPositionHelper_PositionContextMenuPopup_Original(
      popup, grid, margin, taskbarLocation, extra);
  if (popup && grid) {
    try {
      SettleTrayContextMenuTai(
          *static_cast<Controls::Primitives::Popup const*>(popup),
          *static_cast<Controls::Grid const*>(grid));
    } catch (...) {
      // Keep the menu where it is: an exception must not unwind into Explorer.
    }
  }
  g_hookCallCounter--;
}
// Called from the taskbar-icon-size dependency's HookSystemTraySymbols, which
// runs whenever SystemTray.dll is or becomes loaded.
bool HookTrayContextMenuPositionTai(HMODULE systemTrayModule) {
  WindhawkUtils::SYMBOL_HOOK systemTrayHooks[] = {
      {{LR"(struct winrt::Windows::Foundation::Point __cdecl ContextMenuPositionHelper::GetShowPosition(enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,double,struct winrt::Windows::UI::Xaml::Controls::Grid const &,double,double))"},
       &ContextMenuPositionHelper_GetShowPosition_Original,
       ContextMenuPositionHelper_GetShowPosition_Hook},
      {{LR"(void __cdecl ContextMenuPositionHelper::PositionContextMenuPopup(struct winrt::Windows::UI::Xaml::Controls::Primitives::Popup const &,struct winrt::Windows::UI::Xaml::Controls::Grid const &,double,enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,double))"},
       &ContextMenuPositionHelper_PositionContextMenuPopup_Original,
       ContextMenuPositionHelper_PositionContextMenuPopup_Hook},
  };
  const bool hooked = HookSymbolsTai(
      systemTrayModule, systemTrayHooks, ARRAYSIZE(systemTrayHooks));
  Wh_Log(L"[TrayContextMenu] ContextMenuPositionHelper hooks %s",
         hooked ? L"set" : L"unavailable");
  return hooked;
}
static void MoveStartButtonContextMenuAnchorTai(
    winrt::Windows::Foundation::Point& position,
    int taskbarLocation,
    FrameworkElement const& taskbarFrame,
    Thickness const& margin) {
  if (g_unloading || !g_settings_startbuttonposition.startMenuOnTheLeft ||
      (taskbarLocation != kTaskbarLocationTopTai &&
       taskbarLocation != kTaskbarLocationBottomTai)) {
    return;
  }
  // The point is relative to the frame. Move it only when it is the frame's
  // leading corner described above; a point Windows derives some other way is
  // kept.
  if (taskbarFrame.FlowDirection() != FlowDirection::LeftToRight ||
      std::abs(position.X - static_cast<float>(margin.Left)) > 0.5f) {
    return;
  }
  auto xamlRoot = taskbarFrame.XamlRoot();
  ContextMenuTaskbarTai taskbar;
  if (!TryGetContextMenuTaskbarTai(xamlRoot, &taskbar)) {
    return;
  }
  if (!(taskbar.state.lastStartButtonXCalculated > 0.0f)) {
    Wh_Log(L"[StartButtonContextMenu] No start button recorded for monitor %s",
           taskbar.monitorName.c_str());
    return;
  }
  // As far as the Start and Search menus move with AlignFlyoutInner on (see
  // startbuttonposition_start_menu_position_code.cpp), and never left of
  // Windows' own point.
  const auto frameOrigin =
      taskbarFrame.TransformToVisual(nullptr).TransformPoint({0.0f, 0.0f});
  const float shift =
      std::max(0.0f, taskbar.state.lastStartButtonXCalculated -
                         taskbar.innerPaddingDip - frameOrigin.X);
  const float windowsX = frameOrigin.X + position.X;
  const float windowsY = frameOrigin.Y + position.Y;
  position.X += shift;
  Wh_Log(L"[StartButtonContextMenu] %s: anchor %.2f -> %.2f",
         taskbar.monitorName.c_str(), windowsX, windowsX + shift);
  LogContextMenuPlacementToFileTai(
      L"StartButtonContextMenu", L"anchor", taskbar.monitorName.c_str(),
      static_cast<int>(taskbar.state.lastStartButtonXCalculated + 0.5f),
      static_cast<float>(xamlRoot.Size().Width),
      static_cast<float>(margin.Left), 0.0f, 0.0f, windowsX, windowsY,
      windowsX + shift, windowsY);
}
// The Point is returned through a hidden pointer, like GetShowPosition's. The
// TaskbarFrame is passed by value, as a pointer to the caller's copy, which the
// function releases.
using GetLeadingStartFlyoutPosition_t =
    winrt::Windows::Foundation::Point*(WINAPI*)(
        winrt::Windows::Foundation::Point* result,
        int taskbarLocation,
        void* taskbarFrame,
        Thickness const* margin);
GetLeadingStartFlyoutPosition_t GetLeadingStartFlyoutPosition_Original;
winrt::Windows::Foundation::Point* WINAPI GetLeadingStartFlyoutPosition_Hook(
    winrt::Windows::Foundation::Point* result,
    int taskbarLocation,
    void* taskbarFrame,
    Thickness const* margin) {
  g_hookCallCounter++;
  // Take a reference before the call releases the caller's.
  FrameworkElement frame{nullptr};
  try {
    if (void* frameAbi = taskbarFrame ? *static_cast<void**>(taskbarFrame)
                                      : nullptr) {
      winrt::Windows::Foundation::IUnknown frameUnknown;
      winrt::copy_from_abi(frameUnknown, frameAbi);
      frame = frameUnknown.try_as<FrameworkElement>();
    }
  } catch (...) {
    frame = nullptr;
  }
  auto* position = GetLeadingStartFlyoutPosition_Original(
      result, taskbarLocation, taskbarFrame, margin);
  if (position && frame && margin) {
    try {
      MoveStartButtonContextMenuAnchorTai(*position, taskbarLocation, frame,
                                          *margin);
    } catch (...) {
      // Keep Windows' point: an exception must not unwind into Explorer.
    }
  }
  g_hookCallCounter--;
  return position;
}
// Called from the start button position dependency's
// HookTaskbarViewDllSymbolsStartButtonPosition, which runs whenever
// Taskbar.View.dll is or becomes loaded.
bool HookStartButtonContextMenuPositionTai(HMODULE taskbarViewModule) {
  WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
      {{LR"(struct winrt::Windows::Foundation::Point __cdecl GetLeadingStartFlyoutPosition(enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,struct winrt::Taskbar::TaskbarFrame,struct winrt::Windows::UI::Xaml::Thickness const &))"},
       &GetLeadingStartFlyoutPosition_Original,
       GetLeadingStartFlyoutPosition_Hook},
  };
  const bool hooked = HookSymbolsTai(
      taskbarViewModule, taskbarViewHooks, ARRAYSIZE(taskbarViewHooks));
  Wh_Log(L"[StartButtonContextMenu] GetLeadingStartFlyoutPosition hook %s",
         hooked ? L"set" : L"unavailable");
  return hooked;
}
bool ApplyStyle(FrameworkElement const& xamlRootContent, std::wstring monitorName) {
  if (!xamlRootContent) {
    Wh_Log(L"xamlRootContent is null");
    return false;
  }
  try {
  std::lock_guard<std::recursive_mutex> settingsLock(g_settingsMutex);
  auto stateHandle = GetOrCreateTaskbarState(
      monitorName,
      reinterpret_cast<uintptr_t>(GetComIdentityTai(xamlRootContent)));
  if (!stateHandle) {
    Wh_Log(L"Failed to get taskbar state for monitor: %s", monitorName.c_str());
    return false;
  }
  std::lock_guard<std::recursive_mutex> stateLock(stateHandle->mutex);
  auto& state = *stateHandle;
  Wh_Log(L"ApplyStyle for monitor: %s", monitorName.c_str());
  // Fork addition: see g_xamlRootMonitorNamesTai.
  RecordXamlRootMonitorTai(xamlRootContent, monitorName);
  g_scheduled_low_priority_update = false;
  bool forceStyleApply = false;
  int forceStyleApplyPasses = g_force_style_apply_passes.load();
  while (forceStyleApplyPasses > 0) {
    if (g_force_style_apply_passes.compare_exchange_weak(forceStyleApplyPasses, forceStyleApplyPasses - 1)) {
      forceStyleApply = true;
      break;
    }
  }
  bool resetAnimationTargetsThisPass = false;
  int resetAnimationTargetPasses = g_reset_animation_target_passes.load();
  while (resetAnimationTargetPasses > 0) {
    if (g_reset_animation_target_passes.compare_exchange_weak(resetAnimationTargetPasses, resetAnimationTargetPasses - 1)) {
      resetAnimationTargetsThisPass = true;
      forceStyleApply = true;
      break;
    }
  }
  if (resetAnimationTargetsThisPass) {
    ResetAnimationTargetCache(state);
  }
  const float rasterizationScale = GetRasterizationScale(xamlRootContent);
  auto snapPx = [rasterizationScale](float value) -> float {
    return SnapToPhysicalPixel(value, rasterizationScale);
  };
  // Fork addition: on newer builds the XAML root content is the taskbar frame
  // itself. See GetTrayItemFrameTai.
  const bool rootIsTaskFrame =
      winrt::get_class_name(xamlRootContent) == L"Taskbar.TaskbarFrame";
  auto taskFrame = rootIsTaskFrame
      ? xamlRootContent
      : FindChildByClassName(xamlRootContent, L"Taskbar.TaskbarFrame");
  if (!taskFrame) {
    Wh_Log(L"Failed to find Taskbar.TaskbarFrame");
    return false;
  }
   const bool displayGeometryChanged = CheckAndUpdateDisplayGeometrySignature(
      state, xamlRootContent, taskFrame, rasterizationScale);
  if (displayGeometryChanged && !g_unloading) {
    Wh_Log(L"Taskbar display geometry changed; invalidating cached layout targets");
    ResetAnimationTargetCache(state);
    forceStyleApply = true;
    RequestTaskbarDimensionInvalidation();
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
      ArmStyleFollowupPasses(hTaskbarWnd, true);
    }
  }
  // Fork addition: see RequestTaskbarPassTai.
  const bool passRequested =
      g_taskbarPassWindowTai &&
      g_taskbarPassWindowTai == g_applyStyleTaskbarWindowTai;
  auto now = std::chrono::steady_clock::now();
  if (!forceStyleApply && !passRequested && !g_unloading && now - state.lastApplyStyleTime < std::chrono::milliseconds(200)) {
    return true;
  }
  state.lastApplyStyleTime = now;
  auto rootGridTaskBar = FindChildByName(taskFrame, L"RootGrid");
  if (!rootGridTaskBar) {
    Wh_Log(L"Failed to find RootGrid in taskFrame");
    return false;
  }
  auto taskbarFrameRepeater = FindChildByName(rootGridTaskBar, L"TaskbarFrameRepeater");
  if (!taskbarFrameRepeater) {
    Wh_Log(L"Failed to find TaskbarFrameRepeater in rootGridTaskBar");
    return false;
  }
  // Fork addition: see TaskButtonIconStateTai.
  if (!g_unloading) {
    TrackTaskButtonIconsTai(taskbarFrameRepeater);
  }
  // Fork addition: see TaskbarRowWatchTai.
  TaskbarRowWatchTai* rowWatch =
      g_unloading ? nullptr : FindTaskbarRowWatchTai(taskbarFrameRepeater);
  if (rowWatch) {
    rowWatch->taskbarWindow = g_applyStyleTaskbarWindowTai;
    rowWatch->requestedMs = 0;
  }
  // Fork addition: see GetTrayItemFrameTai. With the newer layout the tray is
  // an item of TaskbarFrameRepeater, trayItem below.
  FrameworkElement trayFrame = rootIsTaskFrame
      ? nullptr
      : FindChildByClassName(xamlRootContent, L"SystemTray.SystemTrayFrame");
  FrameworkElement trayItem = nullptr;
  if (!trayFrame) {
    trayItem = FindTrayItemTai(taskbarFrameRepeater, &trayFrame);
  }
  if (!trayFrame) {
    Wh_Log(L"Failed to find SystemTray.SystemTrayFrame");
    return false;
  }
  const bool trayInTaskbarFrame = trayItem != nullptr;
  if (state.loggedTrayLayoutTai != (trayInTaskbarFrame ? 1 : 0)) {
    state.loggedTrayLayoutTai = trayInTaskbarFrame ? 1 : 0;
    Wh_Log(L"[TrayLayout] %s: %s",
           monitorName.c_str(),
           trayInTaskbarFrame
               ? L"tray is an item of TaskbarFrameRepeater"
               : L"tray is beside Taskbar.TaskbarFrame");
  }
  // The tray grid is placed from the pinned frame's origin below, so don't go
  // on without it.
  if (trayInTaskbarFrame && !g_unloading &&
      !TrackTrayItemTransformTai(taskFrame)) {
    Wh_Log(L"[TrayLayout] Failed to pin the tray frame");
    return false;
  }
  auto systemTrayFrameGrid = FindChildByName(trayFrame, L"SystemTrayFrameGrid");
  if (!systemTrayFrameGrid) {
    Wh_Log(L"Failed to find SystemTrayFrameGrid in trayFrame");
    return false;
  }
  auto showDesktopButton = FindChildByName(systemTrayFrameGrid, L"ShowDesktopStack");
  if (!showDesktopButton) {
    Wh_Log(L"Failed to find ShowDesktopStack in systemTrayFrameGrid");
    return false;
  }
  auto taskbarBackground = FindChildByClassName(rootGridTaskBar, L"Taskbar.TaskbarBackground");
  if (!taskbarBackground) {
    Wh_Log(L"Failed to find Taskbar.TaskbarBackground in rootGridTaskBar");
    return false;
  }
  auto backgroundFillParent = FindChildByClassName(taskbarBackground, L"Windows.UI.Xaml.Controls.Grid");
  if (!backgroundFillParent) {
    Wh_Log(L"Failed to find backgroundFillParent in taskbarBackground");
    return false;
  }
  auto backgroundFillChild = FindChildByName(backgroundFillParent, L"BackgroundFill");
  if (!backgroundFillChild) {
    Wh_Log(L"Failed to find BackgroundFill in backgroundFillParent");
    return false;
  }
  auto notificationAreaIcons = FindChildByName(systemTrayFrameGrid, L"NotificationAreaIcons");
  if (!notificationAreaIcons) {
    Wh_Log(L"Failed to find NotificationAreaIcons in systemTrayFrameGrid");
    return false;
  }
  auto itemsPresenter = FindChildByClassName(notificationAreaIcons, L"Windows.UI.Xaml.Controls.ItemsPresenter");
  if (!itemsPresenter) {
    Wh_Log(L"Failed to find ItemsPresenter in notificationAreaIcons");
    return false;
  }
  auto stackPanel = FindChildByClassName(itemsPresenter, L"Windows.UI.Xaml.Controls.StackPanel");
  if (!stackPanel) {
    Wh_Log(L"Failed to find StackPanel in itemsPresenter");
    return false;
  }
  auto taskbarChildrenMeasurement =
      CaptureChildrenLayoutTai(taskbarFrameRepeater);
  bool widgetPresent = IsTaskbarWidgetsEnabled();
  auto widgetElement = widgetPresent
      ? FindCapturedChildByClassNameTai(
            taskbarChildrenMeasurement,
            L"Taskbar.AugmentedEntryPointButton")
      : nullptr;
  auto widgetMainView = widgetElement ? FindChildByName(widgetElement, L"ExperienceToggleButtonRootPanel") : widgetElement;
  widgetPresent = widgetPresent && widgetMainView != nullptr;
  auto widgetElementWidth = widgetPresent && widgetMainView ? widgetMainView.ActualWidth() : 0;
  if (widgetPresent && widgetElementWidth <= 0) {
    Wh_Log(L"Error: widgetPresent && widgetElementWidth<=0");
    return false;
  }
  auto widgetElementInnerChild = widgetPresent ? FindChildByClassName(widgetElement, L"Taskbar.TaskListButtonPanel") : nullptr;
  auto widgetElementVisibleWidth = widgetElementInnerChild ? widgetElementInnerChild.ActualWidth() : 0;
  auto widgetElementVisibleHeight = widgetElementInnerChild ? widgetElementInnerChild.ActualHeight() : 0;
  if (widgetElementInnerChild && widgetElementVisibleWidth <= 0) {
    Wh_Log(L"Error: widgetElementInnerChild && widgetElementVisibleWidth<=0");
    return false;
  }
  if (widgetElementInnerChild && widgetElementVisibleHeight <= 0) {
    Wh_Log(L"Error: widgetElementInnerChild && widgetElementVisibleHeight<=0");
    return false;
  }
  auto overflowButton = FindCapturedChildByClassNameTai(
      taskbarChildrenMeasurement,
      L"Taskbar.OverflowToggleButton");
  bool isOverflowing = overflowButton != nullptr && !IsWeirdFrameworkElement(overflowButton);
  double rootWidth = xamlRootContent.ActualWidth();
  state.lastRootWidth = static_cast<float>(rootWidth);
  const double minimumRootWidth =
      std::max<double>(1.0, static_cast<double>(g_settings.userDefinedTaskbarButtonSize));
  if (!g_unloading && rootWidth < minimumRootWidth) {
    Wh_Log(L"root width is too small");
    return false;
  }
   const double taskbarVirtualSurfaceWidth = g_unloading
      ? rootWidth
      : CalculateDynamicTaskbarVirtualSurfaceWidth(
            taskbarChildrenMeasurement.visualChildCount,
            taskbarChildrenMeasurement.capturedContentWidth,
            rootWidth,
            rasterizationScale,
            trayItem ? trayItem.ActualWidth() : 0.0);
  const bool useVirtualTaskbarSurface =
      !g_unloading &&
      std::isfinite(taskbarVirtualSurfaceWidth) &&
      taskbarVirtualSurfaceWidth > rootWidth + kLayoutToleranceDip;
  if (useVirtualTaskbarSurface) {
    ApplyVirtualTaskbarLayoutSurface(xamlRootContent,
                                     taskFrame,
                                     rootGridTaskBar,
                                     taskbarFrameRepeater,
                                     taskbarBackground,
                                     backgroundFillParent,
                                     backgroundFillChild,
                                     taskbarVirtualSurfaceWidth);
    SetTaskbarOverflowButtonSuppressed(overflowButton, true, &state);
    isOverflowing = false;
  } else {
    SetTaskbarOverflowButtonSuppressed(overflowButton, false, &state);
  }
  const double taskbarLayoutSurfaceWidth = useVirtualTaskbarSurface
      ? std::max(rootWidth, taskbarFrameRepeater.ActualWidth())
      : rootWidth;
  // Fork addition: where the row is going to be, while the positions measured
  // below are still those of taskbarLayoutSurfaceWidth.
  const double taskbarRowSurfaceWidth = useVirtualTaskbarSurface
      ? GetTaskbarRowSurfaceWidthTai(rowWatch, taskbarVirtualSurfaceWidth,
                                     taskbarLayoutSurfaceWidth)
      : rootWidth;
  int childrenCountTaskbar = 0;
  double taskbarLeftEdge = 0.0;
  double taskbarRightEdge = 0.0;
  double startButtonLeft = 0.0;
  double startButtonTop = 0.0;
  double startButtonWidth = 0.0;
  double startButtonHeight = 0.0;
  const uint64_t childStyleGeneration =
      g_taskbarChildStyleGeneration.load(std::memory_order_acquire);
  RefreshChildrenLayoutMeasurementTai(
      taskbarFrameRepeater,
      rootGridTaskBar,
      &taskbarChildrenMeasurement);
  ApplyChildStylesIfRequired(
      taskbarFrameRepeater,
      rootGridTaskBar,
      &taskbarChildrenMeasurement,
      &state.taskbarChildStyleCache,
      childStyleGeneration);
  // Fork addition: see TaskbarRowWatchTai.
  if (rowWatch) {
    rowWatch->row = MeasureTaskbarRowTai(taskbarFrameRepeater);
  }
  const double childrenWidthTaskbarDbl =
      taskbarChildrenMeasurement.totalWidth;
  childrenCountTaskbar = taskbarChildrenMeasurement.validChildrenCount;
  taskbarLeftEdge = taskbarChildrenMeasurement.leftMostEdge;
  taskbarRightEdge = taskbarChildrenMeasurement.rightMostEdge;
  winrt::Windows::Foundation::Rect startButtonAnchorRect{};
  auto startButtonObservation =
      FindCapturedStartButtonTai(taskbarChildrenMeasurement);
  auto startButtonElement = startButtonObservation
      ? startButtonObservation->element
      : nullptr;
  if (startButtonObservation && startButtonObservation->hasValidRootRect) {
    startButtonAnchorRect = startButtonObservation->rootRect;
    startButtonLeft = startButtonAnchorRect.X;
    startButtonTop = startButtonAnchorRect.Y;
    startButtonWidth = startButtonAnchorRect.Width;
    startButtonHeight = startButtonAnchorRect.Height;
    state.lastStartButtonXActual = static_cast<float>(startButtonAnchorRect.X);
  }
  if (!g_unloading && childrenWidthTaskbarDbl <= 0) {
    Wh_Log(L"Error: childrenWidthTaskbarDbl <= 0");
    return false;
  }
  double actualTaskbarBoundsWidthDbl = taskbarRightEdge - taskbarLeftEdge;
  if (actualTaskbarBoundsWidthDbl <= 0.0) {
    actualTaskbarBoundsWidthDbl = childrenWidthTaskbarDbl;
    taskbarLeftEdge = (rootWidth - actualTaskbarBoundsWidthDbl) / 2.0;
    taskbarRightEdge = taskbarLeftEdge + actualTaskbarBoundsWidthDbl;
  }
  // Use the sum of valid child widths as the logical task width. The measured
  // min/max bounds are still useful as an anchor near overflow, but during
  // insert/remove animations they can include temporary gaps from recycled
  // views and make the island width overshoot.
  unsigned int childrenWidthTaskbar = static_cast<unsigned int>(childrenWidthTaskbarDbl + 0.5);
  signed int rightMostEdgeTaskbar = static_cast<signed int>(taskbarRightEdge + 0.5);
  if (!g_unloading && childrenCountTaskbar < 1) {
    Wh_Log(L"Error: childrenCountTaskbar < 1");
    return false;
  }
  const unsigned int minimumTaskbarChildrenWidth =
      static_cast<unsigned int>(std::max<double>(1.0, g_settings.userDefinedTaskbarButtonSize * 0.25));
  if (!g_unloading && childrenWidthTaskbar <= minimumTaskbarChildrenWidth) {
    Wh_Log(L"Error: childrenWidthTaskbar is too small");
    return false;
  }
  if (!g_unloading && rightMostEdgeTaskbar < 0) {
    Wh_Log(L"Error: rightMostEdgeTaskbar < 0");
    return false;
  }
  bool rightMostEdgeChangedTaskbar = (state.lastTaskbarData.rightMostEdge != rightMostEdgeTaskbar);
  if (isOverflowing != state.wasOverflowing) {
    ResetAnimationTargetCache(state);
    forceStyleApply = true;
  }
  if (rightMostEdgeChangedTaskbar || state.lastTaskbarData.rightMostEdge == 0.0 || isOverflowing) {
    state.lastTaskbarData.childrenCount = childrenCountTaskbar;
    state.lastTaskbarData.rightMostEdge = rightMostEdgeTaskbar;
    state.lastTaskbarData.childrenWidth = childrenWidthTaskbar;
  }
  trayFrame.Clip(nullptr);
    DisableElementClip(systemTrayFrameGrid);
  DisableClipForAncestorChain(systemTrayFrameGrid);
  // Fork addition: only with the older layout, where the tray frame is placed
  // in the XAML root. See GetTrayItemFrameTai.
  if (!trayInTaskbarFrame) {
    auto trayHorizontalAlignmentRef = trayFrame
        .GetValue(FrameworkElement::HorizontalAlignmentProperty())
        .try_as<winrt::Windows::Foundation::IReference<HorizontalAlignment>>();
    if (trayHorizontalAlignmentRef && trayHorizontalAlignmentRef.Value() == HorizontalAlignment::Center) {
      trayFrame.SetValue(FrameworkElement::HorizontalAlignmentProperty(), winrt::box_value(HorizontalAlignment::Right));
    }
  }
  // Fork addition. TaskbarFrame and SystemTrayFrame are siblings in the same
  // XAML root grid, and TaskbarOffsetY makes that root 2*TaskbarOffsetY taller
  // than the island, which is drawn inset by TaskbarOffsetY within it. taskFrame
  // is given the full root height below, but trayFrame keeps the bare island
  // height, so where the tray lands is decided entirely by its vertical
  // alignment. Nothing ever set one: this relied on XAML implicitly centering an
  // explicitly sized child, and Windows 11 25H2 stopped resolving it that way,
  // leaving the clock, battery, volume and language indicator off by exactly
  // TaskbarOffsetY (upstream issues #26 and #30). Pin it here rather than beside
  // the height writes below, because those only run when dimensions are
  // invalidated while SystemTrayFrame_Height_Hook rewrites the tray frame on
  // every SystemTrayController::UpdateFrameSize; asserting it on every pass is
  // what stops the misalignment from returning after an Explorer restart. The
  // newer layout (see GetTrayItemFrameTai) puts the tray frame in an item of
  // TaskbarFrameRepeater instead, and the pin is kept there too.
  if (g_unloading) {
    trayFrame.ClearValue(FrameworkElement::VerticalAlignmentProperty());
  } else {
    auto trayVerticalAlignmentRef = trayFrame
        .GetValue(FrameworkElement::VerticalAlignmentProperty())
        .try_as<winrt::Windows::Foundation::IReference<VerticalAlignment>>();
    if (!trayVerticalAlignmentRef ||
        trayVerticalAlignmentRef.Value() != VerticalAlignment::Center) {
      trayFrame.SetValue(FrameworkElement::VerticalAlignmentProperty(), winrt::box_value(VerticalAlignment::Center));
    }
  }
  int childrenCountTray = 0;
  auto trayChildrenMeasurement =
      MeasureValidChildren(systemTrayFrameGrid);
  ApplyChildStylesIfRequired(
      systemTrayFrameGrid,
      nullptr,
      &trayChildrenMeasurement,
      &state.trayChildStyleCache,
      childStyleGeneration);
  double trayFrameWidthDbl = trayChildrenMeasurement.totalWidth;
  childrenCountTray = trayChildrenMeasurement.validChildrenCount;
  if (!g_unloading && trayFrameWidthDbl <= 0) {
    Wh_Log(L"Error: trayFrameWidthDbl <= 0");
    return false;
  }
  if (!g_unloading && childrenCountTray <= 0) {
    Wh_Log(L"Error: childrenCountTray <= 0");
    return false;
  }
  const double showDesktopButtonActualWidth = showDesktopButton ? showDesktopButton.ActualWidth() : 0.0;
  if (g_settings.userDefinedIgnoreShowDesktopButton && showDesktopButtonActualWidth > 0.0) {
    trayFrameWidthDbl = std::max(0.0, trayFrameWidthDbl - showDesktopButtonActualWidth);
  }
  int trayGapPlusExtras = g_settings.userDefinedTrayTaskGap + widgetElementVisibleWidth + (widgetPresent ? -6 + g_settings.userDefinedTrayTaskGap : 0);
  const double trayFrameWidthSafeDbl = std::max(0.0, trayFrameWidthDbl + static_cast<double>(trayGapPlusExtras));
  const unsigned int trayFrameWidth = static_cast<unsigned int>(trayFrameWidthSafeDbl + 0.5);
  if (!g_unloading && childrenCountTray == 0) {
    Wh_Log(L"Error: childrenCountTray == 0");
    return false;
  }
  if (!g_unloading && trayFrameWidth <= 1) {
    Wh_Log(L"Error: trayFrameWidth <= 1");
    return false;
  }
  // TaskItemsAlignment and TaskbarWidthPercent together. The bar keeps the
  // floating island look (rounded, TaskbarOffsetY) and the tray always ends it.
  //
  // TaskbarWidthPercent pins the bar's width, background padding included, to
  // that share of this taskbar's width, which is its screen's width, instead
  // of letting the buttons, the tray and TrayTaskGap decide it. rootWidth is
  // in effective pixels, so the screen's resolution and scale are already in
  // it: 75 gives three quarters of every screen, however large and however
  // scaled. 0 keeps the automatic width. The
  // content (buttons plus tray) is the lower bound, even when it is wider than
  // the screen: the island scale then shrinks the bar to fit, as it does
  // without a width. The upper bound leaves the background padding out, so a
  // large width never makes the bar wider than the screen, plus one physical
  // pixel: at fractional scales (125, 175, 225%) a bar exactly that wide can
  // snap a pixel past one screen edge, and the island would then shrink by a
  // fraction of a percent and soften the icons. A value that had to be
  // clamped is logged (once per applied width) so a "nothing happened" is
  // never silent.
  //
  // TaskItemsAlignment: `island` centres the bar and packs the buttons at its
  // left edge. `center` keeps the buttons on the screen's centre, as Windows'
  // own Center alignment does, and splits the bar's spare width evenly on both
  // sides of them. That makes the bar the centred one moved right by half the
  // tray's width, so the automatic width needs no empty room in the bar. Near
  // the right screen edge the bar stops moving right and grows to the left
  // only, so the buttons stay centred and the gap left of them is the larger
  // one; a full-width bar looks like Windows' own taskbar.
  const bool centerTaskItems = g_settings.userDefinedCenterTaskItems;
  const float taskbarBackgroundPadding =
      static_cast<float>(g_settings.userDefinedTaskbarBackgroundHorizontalPadding);
  const float minimumContentWidth =
      static_cast<float>(childrenWidthTaskbar) + static_cast<float>(trayFrameWidth);
  const float maximumContentWidth =
      std::max(0.0f, static_cast<float>(rootWidth) - (taskbarBackgroundPadding * 2.0f) -
                         1.0f / rasterizationScale);
  const int taskbarWidthPercent = g_settings.userDefinedTaskbarWidthPercent;
  const float fixedTaskbarWidth =
      taskbarWidthPercent > 0
          ? std::max(0.0f, static_cast<float>(rootWidth) *
                                   static_cast<float>(taskbarWidthPercent) / 100.0f -
                               (taskbarBackgroundPadding * 2.0f))
          : 0.0f;
  float targetContentWidth = minimumContentWidth;
  if (fixedTaskbarWidth > 0.0f) {
    targetContentWidth = std::max(minimumContentWidth,
                                  std::min(fixedTaskbarWidth, maximumContentWidth));
    if (state.lastLoggedTaskbarWidthAsked != taskbarWidthPercent ||
        state.lastLoggedTaskbarWidthApplied != targetContentWidth) {
      Wh_Log(L"[TaskbarWidth] %d%% of %.2f -> %.2f (content needs %.2f, screen allows %.2f)",
             taskbarWidthPercent, static_cast<float>(rootWidth), targetContentWidth,
             minimumContentWidth, maximumContentWidth);
      state.lastLoggedTaskbarWidthAsked = taskbarWidthPercent;
      state.lastLoggedTaskbarWidthApplied = targetContentWidth;
    }
  }
  const float centeredContentLeft =
      static_cast<float>((rootWidth - targetContentWidth) / 2.0f);
  // `center`: move the bar right by half the tray's width, but keep its right
  // end one physical pixel inside the background padding, so pixel snapping
  // never puts it past the screen edge (which would shrink the island). No
  // move when the content is wider than the screen.
  const float centerShift = centerTaskItems
      ? std::clamp(static_cast<float>(trayFrameWidth) / 2.0f, 0.0f,
                   std::max(0.0f, centeredContentLeft - taskbarBackgroundPadding -
                                      1.0f / rasterizationScale))
      : 0.0f;
  const float targetContentLeft = snapPx(centeredContentLeft + centerShift);
  // `center`: the buttons on the screen's centre, kept between the bar's left
  // edge and the tray. With the bar moved by half the tray this leaves equal
  // gaps on both sides of them.
  float taskButtonsLeft = targetContentLeft;
  if (centerTaskItems) {
    const float lastTaskButtonsLeft = std::max(
        targetContentLeft,
        targetContentLeft + targetContentWidth -
            static_cast<float>(trayFrameWidth) -
            static_cast<float>(childrenWidthTaskbar));
    taskButtonsLeft = snapPx(std::clamp(
        static_cast<float>((rootWidth - static_cast<double>(childrenWidthTaskbar)) / 2.0),
        targetContentLeft, lastTaskButtonsLeft));
  }
  // The tray sits at the bar's right end. Without a width and outside `center`
  // mode that is right after the buttons, computed as before.
  const float targetTrayLogicalLeft = (centerTaskItems || fixedTaskbarWidth > 0.0f)
      ? snapPx(targetContentLeft + targetContentWidth - static_cast<float>(trayFrameWidth))
      : snapPx(targetContentLeft + static_cast<float>(childrenWidthTaskbar));
  float targetOffsetXTray = snapPx(targetTrayLogicalLeft - static_cast<float>(rootWidth - trayFrameWidth));
  // tray animations
  auto systemTrayFrameGridVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(systemTrayFrameGrid);
  if (!systemTrayFrameGridVisual) {
    Wh_Log(L"Error: !SystemTrayFrameGridVisual");
    return false;
  }
  auto originalOffset = systemTrayFrameGridVisual.Offset();
  if (state.initOffsetX == -1) {
    state.initOffsetX = originalOffset.x;
  }
  auto rootGridTaskBarVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(rootGridTaskBar);
  if (!rootGridTaskBarVisual) {
    Wh_Log(L"Error: !rootGridTaskBarVisual");
    return false;
  }
  auto taskbarFrameRepeaterVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(taskbarFrameRepeater);
  if (!taskbarFrameRepeaterVisual) {
    Wh_Log(L"Error: !taskbarFrameRepeaterVisual");
    return false;
  }
  const float visualOffsetTolerance =
      std::max<float>(static_cast<float>(kLayoutToleranceDip),
                      2.0f / GetRasterizationScale(xamlRootContent));
  // Move the stable RootGrid instead of TaskbarFrameRepeater. The repeater is
  // virtualized and can expose transient/recycled child offsets during insert
  // and remove animations, which makes compositor Offset animations overshoot.
  // RootGrid remains the authoritative visual transform; the repeater itself is
  // kept horizontally neutral below.
  //
  // The Start button rect is sampled in RootGrid coordinates, but it is not used
  // as a live target. During task insertion/removal, Explorer can animate the
  // repeater's internal layout; chasing that transient Start rect causes a
  // feedback loop where RootGrid keeps catching up to Windows' own animation.
  // Only promote the sampled rect to an anchor after it has been stable for a
  // couple of ApplyStyle passes. Until then, keep using the last stable anchor
  // or the edge-clamp fallback from the root-grid version.
  const bool hasStartButtonAnchorSample =
      startButtonWidth > 0.0 &&
      startButtonHeight > 0.0 &&
      std::isfinite(startButtonLeft) &&
      std::isfinite(startButtonTop);
  const bool startButtonSampleChanged =
      hasStartButtonAnchorSample &&
      (!state.hasLastStartButtonAnchorRect ||
       std::abs(state.lastStartButtonAnchorLeft - static_cast<float>(startButtonLeft)) > visualOffsetTolerance ||
       std::abs(state.lastStartButtonAnchorTop - static_cast<float>(startButtonTop)) > visualOffsetTolerance ||
       std::abs(state.lastStartButtonAnchorWidth - static_cast<float>(startButtonWidth)) > visualOffsetTolerance ||
       std::abs(state.lastStartButtonAnchorHeight - static_cast<float>(startButtonHeight)) > visualOffsetTolerance);
  if (hasStartButtonAnchorSample) {
    if (startButtonSampleChanged) {
      state.startButtonAnchorStablePasses = 0;
    } else if (state.startButtonAnchorStablePasses < kStartButtonAnchorStablePassesRequired) {
      state.startButtonAnchorStablePasses++;
    }
    state.lastStartButtonAnchorLeft = static_cast<float>(startButtonLeft);
    state.lastStartButtonAnchorTop = static_cast<float>(startButtonTop);
    state.lastStartButtonAnchorWidth = static_cast<float>(startButtonWidth);
    state.lastStartButtonAnchorHeight = static_cast<float>(startButtonHeight);
    state.hasLastStartButtonAnchorRect = true;
    if (state.startButtonAnchorStablePasses >= kStartButtonAnchorStablePassesRequired) {
      state.stableStartButtonAnchorLeft = static_cast<float>(startButtonLeft);
      state.stableStartButtonAnchorTop = static_cast<float>(startButtonTop);
      state.stableStartButtonAnchorWidth = static_cast<float>(startButtonWidth);
      state.stableStartButtonAnchorHeight = static_cast<float>(startButtonHeight);
      state.hasStableStartButtonAnchorRect = true;
    }
  } else {
    state.hasLastStartButtonAnchorRect = false;
    state.hasStableStartButtonAnchorRect = false;
    state.startButtonAnchorStablePasses = 0;
  }
  const double predictedCenteredTaskbarLeft =
      (taskbarRowSurfaceWidth - static_cast<double>(childrenWidthTaskbar)) / 2.0;
  const double taskbarEdgeClampTolerance =
      std::max<double>(visualOffsetTolerance,
                       static_cast<double>(g_settings.userDefinedTaskbarButtonSize) * 0.25);
  const bool taskbarLayoutIsEdgeClamped =
      isOverflowing ||
      taskbarLeftEdge <= taskbarEdgeClampTolerance ||
      taskbarRightEdge >= taskbarLayoutSurfaceWidth - taskbarEdgeClampTolerance ||
      predictedCenteredTaskbarLeft <= taskbarEdgeClampTolerance;
  // Windows can shift the taskbar item group left before the official overflow
  // button appears, especially when the centered item group would get too close
  // to the tray/suffixed area. Do not turn that into a second live anchor state
  // machine: just broaden the original stable Start-button anchor path for this
  // specific tray-collision condition.
  const double trayFrameLeft = rootWidth - static_cast<double>(trayFrameWidth);
  // The buttons' right end, which in `center` mode is not the bar's left edge
  // plus the buttons.
  const double predictedTaskbarRightOnScreen =
      taskButtonsLeft + static_cast<double>(childrenWidthTaskbar);
  const double predictedGapToTray =
      trayFrameLeft - predictedTaskbarRightOnScreen;
  const double minimumTaskbarToTrayGap =
      std::max<double>(static_cast<double>(visualOffsetTolerance) * 2.0,
                       static_cast<double>(g_settings.userDefinedTaskbarButtonSize) * 0.75);
  const bool taskbarLayoutIsTrayConstrained =
      !useVirtualTaskbarSurface &&
      trayFrameWidth > 0 &&
      taskbarRightEdge > taskbarLeftEdge &&
      predictedGapToTray < minimumTaskbarToTrayGap &&
      std::abs(taskbarLeftEdge - predictedCenteredTaskbarLeft) >
          visualOffsetTolerance;
  const bool stableStartAnchorMatchesCurrentSample =
      state.hasStableStartButtonAnchorRect &&
      hasStartButtonAnchorSample &&
      std::abs(state.stableStartButtonAnchorLeft -
               static_cast<float>(startButtonLeft)) <= visualOffsetTolerance &&
      std::abs(state.stableStartButtonAnchorWidth -
               static_cast<float>(startButtonWidth)) <= visualOffsetTolerance;
  const double fallbackTaskbarAnchorLeft =
      taskbarLayoutIsEdgeClamped ? taskbarLeftEdge : predictedCenteredTaskbarLeft;
  const bool useStableStartButtonAnchor =
      state.hasStableStartButtonAnchorRect &&
      (taskbarLayoutIsEdgeClamped ||
       isOverflowing ||
       (taskbarLayoutIsTrayConstrained && stableStartAnchorMatchesCurrentSample));
  const double taskbarAnchorLeft = useStableStartButtonAnchor
      ? static_cast<double>(state.stableStartButtonAnchorLeft)
      : fallbackTaskbarAnchorLeft;
  float targetTaskRootOffsetX = snapPx(taskButtonsLeft - static_cast<float>(taskbarAnchorLeft));
  // Fork addition: with the newer layout the tray is inside RootGrid, pinned to
  // its origin (see PinTrayFrameToRepeaterOriginTai), so the tray grid's
  // offset is relative to RootGrid, which moves by targetTaskRootOffsetX. The
  // grid's right edge lands where the older layout's formula above puts it.
  if (trayInTaskbarFrame) {
    targetOffsetXTray = snapPx(
        targetTrayLogicalLeft + static_cast<float>(trayFrameWidth) -
        static_cast<float>(systemTrayFrameGrid.ActualWidth()) -
        targetTaskRootOffsetX);
  }
  // The Widgets slot is the leftmost part of `trayFrameWidth`, so the widget is
  // placed from the tray's left edge. That is where the buttons end, unless a
  // TaskbarWidth leaves room between them and the tray.
  float centeredTaskbarRightEdge = targetTrayLogicalLeft;
  float targetWidth = g_unloading
      ? static_cast<float>(rootWidth)
      : (targetContentWidth + (taskbarBackgroundPadding * 2.0f));
  if (targetWidth < 1) {
    Wh_Log(L"Error: targetWidth<1");
    return false;
  }
  const float targetBackgroundLeftScreen =
      snapPx(targetContentLeft - taskbarBackgroundPadding);
  const float targetBackgroundRightScreen =
      snapPx(targetBackgroundLeftScreen + targetWidth);
  const float targetScaleCenterScreenX =
      snapPx((targetBackgroundLeftScreen + targetBackgroundRightScreen) * 0.5f);
  const float targetTaskbarIslandScale = g_unloading
      ? 1.0f
      : CalculateTaskbarIslandScale(targetBackgroundLeftScreen,
                                    targetBackgroundRightScreen,
                                    static_cast<float>(rootWidth),
                                    targetScaleCenterScreenX,
                                    rasterizationScale);
  const float scaledBackgroundLeftScreen = snapPx(
      ApplyScaleToScreenX(targetBackgroundLeftScreen,
                          targetScaleCenterScreenX,
                          targetTaskbarIslandScale));
  const float scaledBackgroundRightScreen = snapPx(
      ApplyScaleToScreenX(targetBackgroundRightScreen,
                          targetScaleCenterScreenX,
                          targetTaskbarIslandScale));
  const bool taskbarIslandScaleTargetChanged =
      !state.hasLastTargetTaskbarIslandScale ||
      std::abs(state.lastTargetTaskbarIslandScale - targetTaskbarIslandScale) > 0.001f ||
      std::abs(state.lastTaskbarIslandScaleCenterX - targetScaleCenterScreenX) > visualOffsetTolerance;
  const uint64_t dimensionInvalidationGeneration =
      g_dimensionInvalidationGeneration.load(std::memory_order_acquire);
  const bool invalidateDimensionsThisPass =
      state.lastDimensionInvalidationGeneration != dimensionInvalidationGeneration;
  UpdateMinimizeAnimationCorrectionForMonitorTai(
      monitorName,
      taskbarChildrenMeasurement,
      useVirtualTaskbarSurface,
      static_cast<double>(targetTaskRootOffsetX),
      static_cast<double>(targetTaskbarIslandScale),
      static_cast<double>(targetScaleCenterScreenX),
      static_cast<double>(rasterizationScale),
      static_cast<double>(scaledBackgroundLeftScreen),
      static_cast<double>(scaledBackgroundRightScreen));
  // Fork addition: keep the taskbar's clickable region matched to the visible
  // island. Uses the POST-scale bounds computed above so the clip tracks the
  // island when it is shrunk on overflow, and the anchored (not centered) left
  // edge. Placed before the "nothing changed" early-out below so it still runs
  // on cheap passes; UpdateTaskbarWindowRegion is a no-op when the window
  // already has the right region.
  {
    HWND taskbarWindow = g_applyStyleTaskbarWindowTai
                             ? g_applyStyleTaskbarWindowTai
                             : FindTaskbarWindowForMonitorTai(monitorName);
    const bool clearRegion =
        g_unloading || g_settings.userDefinedFullWidthTaskbarBackground;
    if (clearRegion) {
      // Fork addition: see TaskbarIslandTai.
      ForgetTaskbarIslandTai(taskbarWindow);
      // Fork addition: see TaskbarRevealZoneTai.
      RestoreTaskbarRevealZoneTai(taskbarWindow);
      RECT current{};
      if (taskbarWindow &&
          GetWindowRgnBox(taskbarWindow, &current) >= SIMPLEREGION &&
          EqualRect(&current, &state.lastRegionBox)) {
        SetOwnTaskbarWindowRegionTai(taskbarWindow, nullptr);
      }
      SetRectEmpty(&state.lastRegionBox);
      state.clipHold = {};
    } else {
      const float regionCorner =
          g_settings.userDefinedTaskbarCornerRadius * targetTaskbarIslandScale;
      const bool regionCornerChanged =
          std::abs(state.lastRegionCorner - regionCorner) > 0.5f;
      if (UpdateTaskbarWindowRegion(
              taskbarWindow, scaledBackgroundLeftScreen,
              scaledBackgroundRightScreen - scaledBackgroundLeftScreen,
              regionCorner, rasterizationScale, regionCornerChanged,
              &state.lastRegionBox, &state.clipHold)) {
        state.lastRegionCorner = regionCorner;
      }
    }
  }
  if (!forceStyleApply && !invalidateDimensionsThisPass && !g_unloading &&
      std::abs(targetOffsetXTray - systemTrayFrameGridVisual.Offset().x) <= visualOffsetTolerance &&
      childrenWidthTaskbar == state.lastChildrenWidthTaskbar &&
      trayFrameWidth == state.lastTrayFrameWidth &&
      std::abs(targetTaskRootOffsetX - rootGridTaskBarVisual.Offset().x) <= visualOffsetTolerance &&
      std::abs(taskbarFrameRepeaterVisual.Offset().x) <= visualOffsetTolerance &&
      !taskbarIslandScaleTargetChanged) {
    Wh_Log(L"taskbar root/tray offsets/scale are within tolerance %f; widths didn't change: %d, %d", visualOffsetTolerance, childrenWidthTaskbar, state.lastTrayFrameWidth);
    return true;
  }
  if (childrenWidthTaskbar < 1) {
    state.lastChildrenWidthTaskbar = 1;
  } else {
    state.lastChildrenWidthTaskbar = static_cast<unsigned int>(childrenWidthTaskbar);
  }
  if (trayFrameWidth < 1) {
    state.lastTrayFrameWidth = 1;
  } else {
    state.lastTrayFrameWidth = static_cast<unsigned int>(trayFrameWidth);
  }
  signed int userDefinedTaskbarOffsetY = (g_settings.userDefinedFlatTaskbarBottomCorners || g_settings.userDefinedFullWidthTaskbarBackground) ? 0 : g_settings.userDefinedTaskbarOffsetY;
  if (ShouldLogTaskbarGeometry(isOverflowing || taskbarLayoutIsEdgeClamped || taskbarLayoutIsTrayConstrained || useStableStartButtonAnchor || targetTaskbarIslandScale < 0.999f || forceStyleApply || invalidateDimensionsThisPass)) {
    Wh_Log(L"[TBGEOM] virtualSurface=%d virtualWidth=%.2f actualRepeaterWidth=%.2f rowSurfaceWidth=%.2f overflowSuppressed=%d parkedButtons=%d",
           useVirtualTaskbarSurface ? 1 : 0,
           taskbarVirtualSurfaceWidth,
           taskbarFrameRepeater.ActualWidth(),
           taskbarRowSurfaceWidth,
           (overflowButton && useVirtualTaskbarSurface) ? 1 : 0,
           taskbarChildrenMeasurement.parkedChildCount);
    Wh_Log(L"[TBGEOM] scale target=%.4f centerX=%.2f rawBg=[%.2f..%.2f] scaledBg=[%.2f..%.2f]",
           targetTaskbarIslandScale,
           targetScaleCenterScreenX,
           targetBackgroundLeftScreen,
           targetBackgroundRightScreen,
           scaledBackgroundLeftScreen,
           scaledBackgroundRightScreen);
    Wh_Log(L"[TBGEOM] trayConstraint=%d predictedGapToTray=%.2f minGap=%.2f stableStartMatches=%d",
           taskbarLayoutIsTrayConstrained ? 1 : 0,
           predictedGapToTray,
           minimumTaskbarToTrayGap,
           stableStartAnchorMatchesCurrentSample ? 1 : 0);
    LogTaskbarGeometryProbe(
        L"ApplyStyle",
        monitorName,
        xamlRootContent,
        taskFrame,
        rootGridTaskBar,
        taskbarFrameRepeater,
        trayFrame,
        systemTrayFrameGrid,
        taskbarBackground,
        backgroundFillChild,
        startButtonElement,
        rootWidth,
        childrenWidthTaskbarDbl,
        taskbarLeftEdge,
        taskbarRightEdge,
        startButtonLeft,
        startButtonTop,
        startButtonWidth,
        startButtonHeight,
        predictedCenteredTaskbarLeft,
        isOverflowing,
        taskbarLayoutIsEdgeClamped,
        useStableStartButtonAnchor,
        targetContentLeft,
        targetContentWidth,
        targetTaskRootOffsetX,
        targetOffsetXTray,
        targetBackgroundLeftScreen,
        targetBackgroundRightScreen,
        state);
  }
  // The Start and Search menus follow the task buttons, not the background's
  // left edge: in `center` mode a TaskbarWidth puts the buttons right of it,
  // and in `island` mode `taskButtonsLeft` is `targetContentLeft`, so this
  // keeps the value it had.
  const float unscaledStartButtonScreenX = useStableStartButtonAnchor
      ? snapPx(state.stableStartButtonAnchorLeft + targetTaskRootOffsetX)
      : snapPx(taskButtonsLeft - taskbarBackgroundPadding);
  state.lastStartButtonXCalculated = snapPx(
      ApplyScaleToScreenX(unscaledStartButtonScreenX,
                          targetScaleCenterScreenX,
                          targetTaskbarIslandScale));
  auto heightValue = (g_settings.userDefinedTaskbarHeight + abs(userDefinedTaskbarOffsetY * 2));
  if (heightValue < g_settings.userDefinedTaskbarHeight / 2) {
    Wh_Log(L"Error: heightValue<g_settings.userDefinedTaskbarHeight/2");
    return false;
  }
  if (invalidateDimensionsThisPass) {
    if (g_settings.userDefinedTaskbarHeight <= 0) {
      Wh_Log(L"Invalid size detected! Panel Height");
      return false;
    }
    if (heightValue <= 0) {
      Wh_Log(L"Invalid size detected! Panel Height");
      return false;
    }
    trayFrame.Height(g_settings.userDefinedTaskbarHeight);
    trayFrame.MaxHeight(g_settings.userDefinedTaskbarHeight);
    taskFrame.Height(heightValue);
    taskFrame.MaxHeight(heightValue);
    taskbarFrameRepeater.Height(g_settings.userDefinedTaskbarHeight);
    taskbarFrameRepeater.MaxHeight(g_settings.userDefinedTaskbarHeight);
    ApplyVirtualTaskbarLayoutSurface(xamlRootContent,
                                     taskFrame,
                                     rootGridTaskBar,
                                     taskbarFrameRepeater,
                                     taskbarBackground,
                                     backgroundFillParent,
                                     backgroundFillChild,
                                     taskbarVirtualSurfaceWidth);
    state.lastDimensionInvalidationGeneration = dimensionInvalidationGeneration;
  }
  // Any previous version of the mod may have left a horizontal Offset
  // animation on the repeater. Clear only X so RootGrid owns task-area X
  // motion, but preserve the repeater's native Y offset. Windows/XAML can use
  // that Y component to vertically align the task buttons with the tray.
  if (std::abs(taskbarFrameRepeaterVisual.Offset().x) > visualOffsetTolerance) {
    auto repeaterOffset = taskbarFrameRepeaterVisual.Offset();
    taskbarFrameRepeaterVisual.StopAnimation(L"Offset");
    taskbarFrameRepeaterVisual.Offset({0.0f, repeaterOffset.y, repeaterOffset.z});
  }
  const float rootGridScaleCenterLocalX =
      snapPx(targetScaleCenterScreenX - targetTaskRootOffsetX);
  const float rootGridScaleCenterLocalY =
      snapPx(static_cast<float>(rootGridTaskBar.ActualHeight()) * 0.5f);
  const float trayScaleCenterLocalX =
      snapPx(targetScaleCenterScreenX - targetTrayLogicalLeft);
  const float trayScaleCenterLocalY =
      snapPx(static_cast<float>(systemTrayFrameGrid.ActualHeight()) * 0.5f);
  SetVisualScaleCenterAndAnimate(rootGridTaskBarVisual,
                                 targetTaskbarIslandScale,
                                 rootGridScaleCenterLocalX,
                                 rootGridScaleCenterLocalY,
                                 0.001f,
                                 !g_unloading);
  // Fork addition: with the newer layout the tray is inside RootGrid and
  // shrinks with it. See GetTrayItemFrameTai.
  SetVisualScaleCenterAndAnimate(systemTrayFrameGridVisual,
                                 trayInTaskbarFrame ? 1.0f : targetTaskbarIslandScale,
                                 trayScaleCenterLocalX,
                                 trayScaleCenterLocalY,
                                 0.001f,
                                 !g_unloading);
  state.lastTargetTaskbarIslandScale = targetTaskbarIslandScale;
  state.lastTaskbarIslandScaleCenterX = targetScaleCenterScreenX;
  state.hasLastTargetTaskbarIslandScale = true;
  if (auto taskRootVisualCompositor = rootGridTaskBarVisual.Compositor()) {
    if (!g_unloading) {
      const bool taskRootOffsetChanged =
          invalidateDimensionsThisPass ||
          !state.hasLastTargetTaskFrameOffsetX ||
          std::abs(state.lastTargetTaskFrameOffsetX - targetTaskRootOffsetX) > visualOffsetTolerance;
      if (taskRootOffsetChanged) {
        auto taskRootOffsetAnimation = taskRootVisualCompositor.CreateVector3KeyFrameAnimation();
        ConfigureTaskbarIslandAnimation(taskRootOffsetAnimation);
        InsertTaskbarIslandKeyFrame(taskRootOffsetAnimation, 1.0f, winrt::Windows::Foundation::Numerics::float3{targetTaskRootOffsetX, rootGridTaskBarVisual.Offset().y, rootGridTaskBarVisual.Offset().z});
        rootGridTaskBarVisual.StartAnimation(L"Offset", taskRootOffsetAnimation);
        state.lastTargetTaskFrameOffsetX = targetTaskRootOffsetX;
        state.hasLastTargetTaskFrameOffsetX = true;
      }
    } else {
      rootGridTaskBarVisual.StopAnimation(L"Offset");
      rootGridTaskBarVisual.Offset({0.0f, 0.0f, rootGridTaskBarVisual.Offset().z});
      taskbarFrameRepeaterVisual.StopAnimation(L"Offset");
      taskbarFrameRepeaterVisual.Offset({0.0f, 0.0f, taskbarFrameRepeaterVisual.Offset().z});
      state.hasLastTargetTaskFrameOffsetX = false;
    }
  }
  auto taskbarVisual = rootGridTaskBarVisual;
  auto trayVisualCompositor = systemTrayFrameGridVisual.Compositor();
    if (trayVisualCompositor) {
    if (!g_unloading) {
      const bool trayOffsetChanged =
          invalidateDimensionsThisPass ||
          !state.hasLastTargetTrayOffsetX ||
          std::abs(state.lastTargetTrayOffsetX - targetOffsetXTray) > visualOffsetTolerance;
      if (trayOffsetChanged) {
        auto trayAnimation = trayVisualCompositor.CreateVector3KeyFrameAnimation();
        ConfigureTaskbarIslandAnimation(trayAnimation);
        InsertTaskbarIslandKeyFrame(trayAnimation, 1.0f, winrt::Windows::Foundation::Numerics::float3{targetOffsetXTray, systemTrayFrameGridVisual.Offset().y, systemTrayFrameGridVisual.Offset().z});
        systemTrayFrameGridVisual.StartAnimation(L"Offset", trayAnimation);
        state.lastTargetTrayOffsetX = targetOffsetXTray;
        state.hasLastTargetTrayOffsetX = true;
      }
    } else {
      systemTrayFrameGridVisual.Offset({0.0f, 0.0f, 0.0f});
      state.hasLastTargetTrayOffsetX = false;
    }
  }
  if (widgetPresent && widgetMainView) {
    if (widgetElement) {
      auto widgetVisualParent = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(widgetElement);
      if (widgetVisualParent && widgetVisualParent.Offset().x != 0.0f) {
        widgetVisualParent.Offset({0.0f, widgetVisualParent.Offset().y, widgetVisualParent.Offset().z});
      }
    }
    auto widgetVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(widgetMainView);
     if (widgetVisual) {
      if (!g_unloading) {
        auto compositorWidget = widgetVisual.Compositor();
        if (compositorWidget) {
          // Widget visual is inside the RootGrid-shifted subtree, so its local
          // target must exclude the RootGrid compositor offset. Its slot is the
          // leftmost part of `trayFrameWidth`, so it is placed from the tray's
          // left edge (centeredTaskbarRightEdge).
          float targetOffsetXWidget =
              centeredTaskbarRightEdge - targetTaskRootOffsetX - 8.0f + g_settings.userDefinedTrayTaskGap;
          targetOffsetXWidget = snapPx(targetOffsetXWidget);
          float targetOffsetYWidget = snapPx(static_cast<float>(abs(g_settings.userDefinedTaskbarHeight - widgetElementVisibleHeight)));
          const bool widgetOffsetChanged =
              invalidateDimensionsThisPass ||
              !state.hasLastTargetWidgetOffset ||
              std::abs(state.lastTargetWidgetOffsetX - targetOffsetXWidget) > visualOffsetTolerance ||
              std::abs(state.lastTargetWidgetOffsetY - targetOffsetYWidget) > visualOffsetTolerance;
          if (widgetOffsetChanged) {
            auto widgetOffsetAnimation = compositorWidget.CreateVector3KeyFrameAnimation();
            ConfigureTaskbarIslandAnimation(widgetOffsetAnimation);
            InsertTaskbarIslandKeyFrame(widgetOffsetAnimation, 1.0f, winrt::Windows::Foundation::Numerics::float3{targetOffsetXWidget, targetOffsetYWidget, taskbarVisual.Offset().z});
            widgetVisual.StartAnimation(L"Offset", widgetOffsetAnimation);
            state.lastTargetWidgetOffsetX = targetOffsetXWidget;
            state.lastTargetWidgetOffsetY = targetOffsetYWidget;
            state.hasLastTargetWidgetOffset = true;
          }
        }
      } else {
        widgetVisual.Offset({0.0f, 0.0f, 0.0f});
        state.hasLastTargetWidgetOffset = false;
      }
    }
  }
  if (state.lastTargetWidth <= static_cast<float>(minimumTaskbarChildrenWidth)) {
    state.lastTargetWidth = static_cast<float>(rootWidth);
    if (!g_unloading && state.lastTargetWidth <= 0) {
      Wh_Log(L"Error: g_unloading && state.lastTargetWidth <= 0");
      return false;
    }
  }
  const float targetWidthRect = !g_settings.userDefinedFullWidthTaskbarBackground ? targetWidth : static_cast<float>(rootWidth);
  if (!g_unloading && targetWidthRect <= 0) {
    Wh_Log(L"Error: targetWidthRect<=0");
    return false;
  }
  int rightMostEdgeTray = static_cast<int>(scaledBackgroundRightScreen + 0.5f);
  if (state.lastRightMostEdgeTray != rightMostEdgeTray) {
    state.lastRightMostEdgeTray = rightMostEdgeTray;
    Wh_SetIntValue((L"lastRightMostEdgeTray_" + monitorName).c_str(), rightMostEdgeTray);
  }
  float leftMostEdgeTray = scaledBackgroundRightScreen - (static_cast<float>(trayFrameWidth) * targetTaskbarIslandScale);
  if (leftMostEdgeTray != state.lastLeftMostEdgeTray) {
    state.lastLeftMostEdgeTray = leftMostEdgeTray;
    Wh_SetIntValue((L"lastLeftMostEdgeTray_" + monitorName).c_str(), static_cast<int>(leftMostEdgeTray));
  }
  // Fork addition: see g_languageIndicatorCentersXDip.
  // With the newer layout the grid sits at RootGrid's origin plus its offset,
  // and RootGrid scales about targetScaleCenterScreenX. See
  // PinTrayFrameToRepeaterOriginTai.
  const float trayGridLeftScreenX = trayInTaskbarFrame
      ? targetTaskRootOffsetX + targetOffsetXTray
      : static_cast<float>(trayFrame.ActualOffset().x +
                           systemTrayFrameGrid.ActualOffset().x) +
            targetOffsetXTray;
  RecordLanguageIndicatorCenterTai(
      monitorName, systemTrayFrameGrid, trayGridLeftScreenX,
      trayInTaskbarFrame ? targetScaleCenterScreenX
                         : trayGridLeftScreenX + trayScaleCenterLocalX,
      targetTaskbarIslandScale);
  const auto targetHeightPrelim = (!g_settings.userDefinedFullWidthTaskbarBackground ? g_settings.userDefinedTaskbarHeight : xamlRootContent.ActualHeight());
  if (!g_unloading && targetHeightPrelim <= 0) {
    Wh_Log(L"Error: targetHeightPrelim<=0");
    return false;
  }
  const auto clipHeight = static_cast<float>(targetHeightPrelim + ((g_settings.userDefinedFlatTaskbarBottomCorners) ? (targetHeightPrelim - g_settings.userDefinedTaskbarCornerRadius) : 0.0f));
  if (!g_unloading && clipHeight <= 0) {
    Wh_Log(L"Error: clipHeight<=0");
    return false;
  }
  // Fork addition: see TrayOriginalTai.
  RestoreTrayPropertiesTai();
  ProcessStackPanelChildren(stackPanel, clipHeight);
  ChangeControlCenterIconSize(systemTrayFrameGrid);
  auto trayOverflowArrowNotifyIconStack = FindChildByName(systemTrayFrameGrid, L"NotifyIconStack");
  if (trayOverflowArrowNotifyIconStack) {
    SetDividerForElement(trayOverflowArrowNotifyIconStack, clipHeight, g_settings.userDefinedTrayAreaDivider, true);
  } else {
    SetDividerForElement(stackPanel, clipHeight, g_settings.userDefinedTrayAreaDivider, true);
  }
  //  if (widgetPresent && widgetElementInnerChild) {
  //    SetDividerForElement(widgetElementInnerChild, clipHeight, widgetPresent && g_settings.userDefinedTrayAreaDivider, true);
  //  }
  const bool shouldApplyCustomTaskbarBackground = !g_unloading && g_settings.userDefinedCustomizeTaskbarBackground;
  const bool shouldClearCustomTaskbarBackground = g_unloading || (!shouldApplyCustomTaskbarBackground && state.hasCustomTaskbarBackgroundVisuals);
  auto taskbarStroke = FindChildByName(backgroundFillParent, L"BackgroundStroke");
  auto screenEdgeStroke = FindChildByName(rootGridTaskBar, L"ScreenEdgeStroke");
  // you can also try SystemAccentColor
  auto backgroundFillVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(backgroundFillChild);
  auto compositorTaskBackground = backgroundFillVisual
      ? backgroundFillVisual.Compositor()
      : nullptr;
  const uintptr_t backgroundFillIdentity =
      reinterpret_cast<uintptr_t>(winrt::get_abi(backgroundFillChild));
  const bool backgroundFillChanged =
      state.backgroundFillIdentity != backgroundFillIdentity;
  const bool backgroundStyleChanged =
      backgroundFillChanged ||
      state.lastBackgroundStyleGeneration != childStyleGeneration;
  bool backgroundBrushReady = true;
  if (shouldApplyCustomTaskbarBackground) {
    if (taskbarStroke) {
      taskbarStroke.Opacity(0.0);
    }
    if (screenEdgeStroke) {
      screenEdgeStroke.Opacity(0.0);
    }
    if (!state.hasCustomTaskbarBackgroundVisuals || backgroundStyleChanged) {
      backgroundBrushReady =
          ApplyWindhawkBlurToBackgroundFill(backgroundFillChild);
    }
    state.backgroundFillIdentity = backgroundFillIdentity;
    state.hasCustomTaskbarBackgroundVisuals = true;
//    For custom brush
//    auto compositor = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(backgroundFillChild).Compositor();
//    float blurAmount = float(g_settings.userDefinedTaskbarBackgroundLuminosity);
//    winrt::Windows::Foundation::Numerics::float4 tint = {0,0,0,0};
//    auto blurBrush = winrt::make<XamlBlurBrush>(compositor, blurAmount, tint);
//    auto rectangle = backgroundFillChild.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>();
//    if (rectangle){
//    rectangle.Fill(blurBrush);
//    }
  } else if (shouldClearCustomTaskbarBackground) {
    if (taskbarStroke) {
      taskbarStroke.ClearValue(UIElement::OpacityProperty());
    }
    if (screenEdgeStroke) {
      screenEdgeStroke.ClearValue(UIElement::OpacityProperty());
    }
    ClearWindhawkBlurFromBackgroundFill(backgroundFillChild);
    if (backgroundFillVisual) {
      backgroundFillVisual.Clip(nullptr);
    }
    winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
        SetElementChildVisual(
            backgroundFillChild,
            winrt::Windows::UI::Composition::Visual{nullptr});
    ResetBackgroundVisualCache(state);
    state.hasCustomTaskbarBackgroundVisuals = false;
  }
  // borders and corners
  if (shouldApplyCustomTaskbarBackground) {
    if (backgroundFillVisual) {
      if (compositorTaskBackground) {
        const float userDefinedTaskbarBorderThicknessFloat = static_cast<float>(g_settings.userDefinedTaskbarBorderThickness);
        // BackgroundFill belongs to RootGrid, and RootGrid is now translated.
        // Convert the desired screen-space island left into RootGrid-local
        // coordinates so the island background and task/tray content stay in
        // the same coordinate system.
        const float offsetXRect = snapPx(targetBackgroundLeftScreen - targetTaskRootOffsetX);
        const float newOffsetYRect = snapPx(static_cast<float>(abs(userDefinedTaskbarOffsetY)) );
        const bool backgroundShapeTargetChanged =
            std::abs(state.lastBackgroundShapeTargetWidth - targetWidthRect) > visualOffsetTolerance ||
            std::abs(state.lastBackgroundShapeTargetHeight - clipHeight) > visualOffsetTolerance ||
            std::abs(state.lastBackgroundShapeTargetOffsetX - offsetXRect) > visualOffsetTolerance ||
            std::abs(state.lastBackgroundShapeTargetOffsetY - newOffsetYRect) > visualOffsetTolerance;
        TaskbarBackgroundCompositionResourcesTai backgroundResources;
        bool createdBackgroundResources = false;
        if (backgroundFillChanged ||
            !TryGetTaskbarBackgroundCompositionResourcesTai(
                backgroundFillChild,
                backgroundFillVisual,
                &backgroundResources)) {
          createdBackgroundResources =
              CreateTaskbarBackgroundCompositionResourcesTai(
                  backgroundFillChild,
                  backgroundFillVisual,
                  compositorTaskBackground,
                  &backgroundResources);
        }
        if (backgroundResources.clipGeometry &&
            backgroundResources.borderVisual &&
            backgroundResources.borderGeometry &&
            backgroundResources.borderShape &&
            backgroundResources.borderBrush) {
          if (createdBackgroundResources || backgroundStyleChanged) {
            const float borderCornerRadius =
                g_settings.userDefinedTaskbarCornerRadius -
                userDefinedTaskbarBorderThicknessFloat / 2.0f;
            backgroundResources.clipGeometry.CornerRadius({
                g_settings.userDefinedTaskbarCornerRadius,
                g_settings.userDefinedTaskbarCornerRadius});
            backgroundResources.borderGeometry.CornerRadius({
                borderCornerRadius,
                borderCornerRadius});
            backgroundResources.borderGeometry.Offset({
                userDefinedTaskbarBorderThicknessFloat / 2.0f,
                userDefinedTaskbarBorderThicknessFloat / 2.0f});
            backgroundResources.borderShape.StrokeThickness(
                g_settings.userDefinedTaskbarBorderThickness);
            backgroundResources.borderShape.FillBrush(nullptr);
            backgroundResources.borderBrush.Color({
                g_settings.userDefinedTaskbarBorderOpacity,
                static_cast<BYTE>(g_settings.borderColorR),
                static_cast<BYTE>(g_settings.borderColorG),
                static_cast<BYTE>(g_settings.borderColorB)});
            backgroundResources.borderGeometry.Size({
                std::max(
                    0.0f,
                    targetWidthRect - userDefinedTaskbarBorderThicknessFloat),
                std::max(
                    0.0f,
                    clipHeight - userDefinedTaskbarBorderThicknessFloat)});
          }
          if (createdBackgroundResources ||
              backgroundShapeTargetChanged ||
              backgroundStyleChanged) {
            float animationStartWidth = targetWidthRect;
            float animationStartOffsetX = offsetXRect;
            float animationStartOffsetY = newOffsetYRect;
            const int64_t animationNowMs = DelayedApplyNowMs();
            const bool canContinueRunningBackgroundAnimation =
                !invalidateDimensionsThisPass &&
                state.backgroundAnimationStartMs > 0 &&
                animationNowMs - state.backgroundAnimationStartMs <
                    kTaskbarIslandAnimationDurationMs;
            if (!g_settings.userDefinedFullWidthTaskbarBackground) {
              if (canContinueRunningBackgroundAnimation) {
                animationStartWidth = EstimateAnimationValue(state.backgroundAnimationFromWidth, state.backgroundAnimationToWidth, state.backgroundAnimationStartMs, animationNowMs);
                animationStartOffsetX = EstimateAnimationValue(state.backgroundAnimationFromOffsetX, state.backgroundAnimationToOffsetX, state.backgroundAnimationStartMs, animationNowMs);
                animationStartOffsetY = EstimateAnimationValue(state.backgroundAnimationFromOffsetY, state.backgroundAnimationToOffsetY, state.backgroundAnimationStartMs, animationNowMs);
              } else if (state.lastTargetWidth > static_cast<float>(minimumTaskbarChildrenWidth) && std::abs(state.lastTargetWidth - rootWidth) > visualOffsetTolerance) {
                animationStartWidth = state.lastTargetWidth;
                animationStartOffsetX = state.lastTargetOffsetX == 0.0f ? offsetXRect : snapPx(state.lastTargetOffsetX);
                animationStartOffsetY = snapPx(state.lastTargetOffsetY);
              }
            }
            // Fork addition: a glide still under way goes on from where it is,
            // as those of the buttons and the tray do. Only the compositor
            // knows where that is. The estimate above is off by up to a
            // quarter of the way, and when a second window closed during the
            // first one's glide, the island's ends jumped by that much.
            const bool continueFromCurrentValues =
                canContinueRunningBackgroundAnimation &&
                !createdBackgroundResources && !backgroundStyleChanged &&
                !g_settings.userDefinedFullWidthTaskbarBackground;
            if (!continueFromCurrentValues) {
              backgroundResources.clipGeometry.StopAnimation(L"Size");
              backgroundResources.clipGeometry.StopAnimation(L"Offset");
              backgroundResources.borderVisual.StopAnimation(L"Size");
              backgroundResources.borderVisual.StopAnimation(L"Offset");
              backgroundResources.borderGeometry.StopAnimation(L"Size");
            }
            if (!g_settings.userDefinedFullWidthTaskbarBackground) {
              if (!continueFromCurrentValues) {
                backgroundResources.clipGeometry.Size(
                    {animationStartWidth, clipHeight});
                backgroundResources.borderVisual.Size(
                    {animationStartWidth, clipHeight});
                backgroundResources.borderGeometry.Size({
                    std::max(
                        0.0f,
                        animationStartWidth -
                            userDefinedTaskbarBorderThicknessFloat),
                    std::max(
                        0.0f,
                        clipHeight - userDefinedTaskbarBorderThicknessFloat)});
                backgroundResources.clipGeometry.Offset(
                    {animationStartOffsetX, animationStartOffsetY});
                backgroundResources.borderVisual.Offset(
                    {animationStartOffsetX, animationStartOffsetY, 0.0f});
              }
              auto sizeAnimationRect = compositorTaskBackground.CreateVector2KeyFrameAnimation();
              ConfigureTaskbarIslandAnimation(sizeAnimationRect);
              if (!continueFromCurrentValues) {
                sizeAnimationRect.InsertKeyFrame(0.0f, {animationStartWidth, clipHeight});
              }
              InsertTaskbarIslandKeyFrame(sizeAnimationRect, 1.0f, winrt::Windows::Foundation::Numerics::float2{targetWidthRect, clipHeight});
              auto sizeAnimationBorderGeometry = compositorTaskBackground.CreateVector2KeyFrameAnimation();
              ConfigureTaskbarIslandAnimation(sizeAnimationBorderGeometry);
              if (!continueFromCurrentValues) {
                sizeAnimationBorderGeometry.InsertKeyFrame(0.0f, {animationStartWidth - userDefinedTaskbarBorderThicknessFloat, clipHeight - userDefinedTaskbarBorderThicknessFloat});
              }
              InsertTaskbarIslandKeyFrame(sizeAnimationBorderGeometry, 1.0f, winrt::Windows::Foundation::Numerics::float2{targetWidthRect - userDefinedTaskbarBorderThicknessFloat, clipHeight - userDefinedTaskbarBorderThicknessFloat});
              backgroundResources.clipGeometry.StartAnimation(
                  L"Size",
                  sizeAnimationRect);
              backgroundResources.borderVisual.StartAnimation(
                  L"Size",
                  sizeAnimationRect);
              backgroundResources.borderGeometry.StartAnimation(
                  L"Size",
                  sizeAnimationBorderGeometry);
              auto offsetAnimationRect = compositorTaskBackground.CreateVector2KeyFrameAnimation();
              ConfigureTaskbarIslandAnimation(offsetAnimationRect);
              if (!continueFromCurrentValues) {
                offsetAnimationRect.InsertKeyFrame(0.0f, {animationStartOffsetX, animationStartOffsetY});
              }
              InsertTaskbarIslandKeyFrame(offsetAnimationRect, 1.0f, winrt::Windows::Foundation::Numerics::float2{offsetXRect, newOffsetYRect});
              auto offsetAnimationRect3V = compositorTaskBackground.CreateVector3KeyFrameAnimation();
              ConfigureTaskbarIslandAnimation(offsetAnimationRect3V);
              if (!continueFromCurrentValues) {
                offsetAnimationRect3V.InsertKeyFrame(0.0f, {animationStartOffsetX, animationStartOffsetY, 0.0f});
              }
              InsertTaskbarIslandKeyFrame(offsetAnimationRect3V, 1.0f, winrt::Windows::Foundation::Numerics::float3{offsetXRect, newOffsetYRect, 0.0f});
              backgroundResources.clipGeometry.StartAnimation(
                  L"Offset",
                  offsetAnimationRect);
              backgroundResources.borderVisual.StartAnimation(
                  L"Offset",
                  offsetAnimationRect3V);
              state.backgroundAnimationFromWidth = animationStartWidth;
              state.backgroundAnimationToWidth = targetWidthRect;
              state.backgroundAnimationFromOffsetX = animationStartOffsetX;
              state.backgroundAnimationToOffsetX = offsetXRect;
              state.backgroundAnimationFromOffsetY = animationStartOffsetY;
              state.backgroundAnimationToOffsetY = newOffsetYRect;
              state.backgroundAnimationStartMs = animationNowMs;
              state.lastTargetOffsetX = offsetXRect;
              state.lastTargetOffsetY = newOffsetYRect;
            } else {
              state.lastTargetOffsetX = 0;
              state.lastTargetOffsetY = 0;
              state.backgroundAnimationStartMs = 0;
              backgroundResources.clipGeometry.Size(
                  {targetWidthRect, clipHeight});
              backgroundResources.borderVisual.Size({targetWidthRect, clipHeight});
              if(rootGridTaskBarVisual){
              backgroundResources.clipGeometry.Offset({static_cast<float>(-rootGridTaskBarVisual.Offset().x), 0.0f});
              backgroundResources.borderVisual.Offset({static_cast<float>(-rootGridTaskBarVisual.Offset().x), 0.0f, 0.0f});
              }
              backgroundResources.borderGeometry.Size({
                  std::max(
                      0.0f,
                      targetWidthRect - userDefinedTaskbarBorderThicknessFloat),
                  std::max(
                      0.0f,
                      clipHeight - userDefinedTaskbarBorderThicknessFloat)});
            }
            state.lastBackgroundShapeTargetWidth = targetWidthRect;
            state.lastBackgroundShapeTargetHeight = clipHeight;
            state.lastBackgroundShapeTargetOffsetX = offsetXRect;
            state.lastBackgroundShapeTargetOffsetY = newOffsetYRect;
          }
          if (backgroundBrushReady) {
            state.lastBackgroundStyleGeneration = childStyleGeneration;
          }
        }
      }
    }
  }
  state.wasOverflowing = isOverflowing;
  state.lastTargetWidth = targetWidth;
  g_initial_style_apply_completed = true;
  g_initial_style_apply_not_before_ms = 0;
  return true;
  } catch (winrt::hresult_error const& ex) {
    Wh_Log(L"ApplyStyle failed %08X: %s", ex.code(), ex.message().c_str());
  } catch (std::exception const& ex) {
    Wh_Log(L"ApplyStyle failed: %S", ex.what());
  } catch (...) {
    Wh_Log(L"ApplyStyle failed: %08X", winrt::to_hresult());
  }
  return false;
}
void ApplySettings(HWND hTaskbarWnd) {
  if (hTaskbarWnd && IsWindow(hTaskbarWnd)) {
    RunFromWindowThread(hTaskbarWnd, [](void* pParam) { ApplySettingsFromTaskbarThread(); }, 0);
  }
}
void RefreshSettings() {
  unsigned int oldTaskbarButtonSize;
  {
    std::lock_guard<std::recursive_mutex> settingsLock(g_settingsMutex);
    oldTaskbarButtonSize = g_settings.userDefinedTaskbarButtonSize;
  }
  Wh_ModSettingsChangedTBIconSize();
  Wh_ModSettingsChangedStartButtonPosition();
  UpdateGlobalSettings();
  RequestTaskbarChildStyleRefresh();
  RequestTaskbarDimensionInvalidation();
  unsigned int newTaskbarButtonSize;
  {
    std::lock_guard<std::recursive_mutex> settingsLock(g_settingsMutex);
    newTaskbarButtonSize = g_settings.userDefinedTaskbarButtonSize;
  }
  if (!g_unloading && oldTaskbarButtonSize > 0 &&
      oldTaskbarButtonSize != newTaskbarButtonSize) {
    RequestTaskbarButtonSizeRelayout();
  }
}
void ResetGlobalVars() {
  for (const auto& stateHandle : GetTaskbarStatesSnapshot()) {
    std::lock_guard<std::recursive_mutex> stateLock(stateHandle->mutex);
    auto& state = *stateHandle;
    state.lastTaskbarData.childrenCount = 0;
    state.lastTaskbarData.rightMostEdge = 0;
    // state.lastTaskbarData.childrenWidth = 0;
    state.lastChildrenWidthTaskbar = 0;
    // state.lastTrayFrameWidth = 0;
    state.wasOverflowing = false;
  }
  RequestTaskbarDimensionInvalidation();
}
bool g_PartialMode = false;
void Wh_ModSettingsChanged() {
  if (g_PartialMode) {
    return;
  }
  Wh_Log(L"Settings Changed");
  ResetGlobalVars();
  RefreshSettings();
  ApplySettings(FindCurrentProcessTaskbarWnd());
}
bool IsExplorer() {
  wchar_t processPath[MAX_PATH];
  if (GetModuleFileName(NULL, processPath, MAX_PATH)) {
    const wchar_t* processName = wcsrchr(processPath, L'\\');
    if (processName && _wcsicmp(processName + 1, L"explorer.exe") == 0) {
      return true;
    }
  }
  return false;
}
// Fork addition: see RecordStartMenuFrameFromRegionTai.
bool IsStartMenuProcessTai() {
  wchar_t processPath[MAX_PATH];
  if (GetModuleFileName(NULL, processPath, MAX_PATH)) {
    const wchar_t* processName = wcsrchr(processPath, L'\\');
    if (processName &&
        _wcsicmp(processName + 1, L"StartMenuExperienceHost.exe") == 0) {
      return true;
    }
  }
  return false;
}
using SetWindowPos_t = BOOL(WINAPI*)(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags);
SetWindowPos_t SetWindowPos_Original = nullptr;
std::wstring GetProcessExeName(DWORD processId) {
  std::wstring result = L"<unknown>";
  HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
  if (hProcess) {
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    if (QueryFullProcessImageNameW(hProcess, 0, path, &size)) {
      std::wstring fullPath = path;
      size_t pos = fullPath.find_last_of(L"\\/");
      result = (pos != std::wstring::npos) ? fullPath.substr(pos + 1) : fullPath;
    }
    CloseHandle(hProcess);
  }
  return result;
}
BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
  auto callOriginal = [&]() -> BOOL {
    return SetWindowPos_Original
        ? SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags)
        : FALSE;
  };
  // Fork addition: this hook sees every SetWindowPos in every process the mod
  // loads into, and Explorer's UI threads make them all the time. Only three
  // kinds of window are changed below, so the window class is checked first.
  // Settings are read from the registry on every call and the process name
  // needs OpenProcess, so both wait for a window of one of those classes.
  WCHAR className[64];
  if (g_unloading || !hWnd ||
      !GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
    return callOriginal();
  }
  const bool isInputSwitch =
      _wcsicmp(className, L"Shell_InputSwitchTopLevelWindow") == 0;
  const bool isControlCenter = _wcsicmp(className, L"ControlCenterWindow") == 0;
  const bool isTaskbar = _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
                         _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
  DWORD processId = 0;
  if ((!isInputSwitch && !isControlCenter && !isTaskbar) ||
      !GetWindowThreadProcessId(hWnd, &processId)) {
    return callOriginal();
  }
  Wh_Log(L"[SetWindowPos] PID: %lu | Class: %s | HWND: 0x%p | Pos: (%d,%d) Size: %dx%d Flags: 0x%08X",
         processId,
         className,
         hWnd,
         X,
         Y,
         cx,
         cy,
         uFlags);
  // Fork addition: see g_languageIndicatorCentersXDip.
  if (isInputSwitch && !(uFlags & SWP_NOMOVE) &&
      processId == GetCurrentProcessId() &&
      Wh_GetIntSetting(L"Flyouts.MoveFlyoutKeyboardLayout") != 0) {
    X = PlaceInputSwitchFlyoutXTai(hWnd, X, Y, cx, cy, uFlags);
  }
  if (isControlCenter && Wh_GetIntSetting(L"Flyouts.MoveFlyoutControlCenter") != 0 &&
      _wcsicmp(GetProcessExeName(processId).c_str(), L"ShellHost.exe") == 0) {
    HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    if (!monitor) {
      return callOriginal();
    }
    auto monitorName = GetMonitorName(monitor);
    if (monitorName.empty()) {
      Wh_Log(L"[SetWindowPos] Failed to resolve monitor name");
      return callOriginal();
    }
    int lastRecordedTrayRightMostEdgeForMonitor = Wh_GetIntValue((L"lastRightMostEdgeTray_" + monitorName).c_str(), -1);
    if (lastRecordedTrayRightMostEdgeForMonitor > 0) {
      UINT monitorDpiX = 96;
      UINT monitorDpiY = 96;
      if (FAILED(GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY)) ||
          monitorDpiX == 0) {
        monitorDpiX = 96;
        monitorDpiY = 96;
      }
      float dpiScale = static_cast<float>(monitorDpiX) / 96.0f;
      const int flyoutInnerPaddingPx = GetFlyoutInnerPaddingPx(dpiScale);
      X = static_cast<int>(lastRecordedTrayRightMostEdgeForMonitor * dpiScale + flyoutInnerPaddingPx - (Wh_GetIntSetting(L"Flyouts.AlignFlyoutInner") ? cx : (cx / 2.0f)));
      Wh_Log(L"[SetWindowPos] New X %d", X);
    } else {
      Wh_Log(L"[SetWindowPos] No reference state for monitor %s", monitorName.c_str());
    }
  }
  // Fork addition: see TaskbarRevealZoneTai.
  if (isTaskbar && !(uFlags & SWP_NOMOVE) &&
      processId == GetCurrentProcessId()) {
    const BOOL result = callOriginal();
    if (result) {
      ApplyTaskbarRevealZoneAfterMoveTai(hWnd);
    }
    return result;
  }
  return callOriginal();
}
// Fork addition: see StartMenuFrameRecordTai. Runs in the Start menu's
// process with the region Start is about to give its window. The system owns
// a region once it is set, so it is read first.
void RecordStartMenuFrameFromRegionTai(HWND window, HRGN region) {
  if (!window || !region || g_inStartDockedUpdateWindowRegionTai) {
    return;
  }
  DWORD processId = 0;
  WCHAR className[64];
  if (!GetWindowThreadProcessId(window, &processId) ||
      processId != GetCurrentProcessId() ||
      !GetClassNameW(window, className, ARRAYSIZE(className)) ||
      _wcsicmp(className, L"Windows.UI.Core.CoreWindow") != 0) {
    return;
  }
  RECT box{};
  RECT windowRect{};
  const int regionType = GetRgnBox(region, &box);
  if ((regionType != SIMPLEREGION && regionType != COMPLEXREGION) ||
      !GetWindowRect(window, &windowRect)) {
    return;
  }
  const int windowWidth = windowRect.right - windowRect.left;
  const int windowHeight = windowRect.bottom - windowRect.top;
  // Only a panel narrower than its window, as the redesigned Start menu's is.
  if (windowWidth <= 0 || windowHeight <= 0 || box.left < 0 ||
      box.right <= box.left || box.right > windowWidth ||
      box.right - box.left >= windowWidth) {
    return;
  }
  HMONITOR monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
  UINT dpiX = 0;
  UINT dpiY = 0;
  if (!monitor ||
      FAILED(GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY)) ||
      dpiX == 0) {
    return;
  }
  StoreStartMenuFrameTai(GetMonitorName(monitor), windowWidth, windowHeight,
                         dpiX, box.left, box.right);
}
// Fork addition: see TaskbarRevealZoneTai.
using SetWindowRgn_t = decltype(&SetWindowRgn);
SetWindowRgn_t SetWindowRgn_Original = nullptr;
int WINAPI SetWindowRgn_Hook(HWND hWnd, HRGN hRgn, BOOL bRedraw) {
  // Fork addition: in the Start menu's process this hook only records where
  // Start draws its panel. See StartMenuFrameRecordTai.
  if (g_PartialMode) {
    RecordStartMenuFrameFromRegionTai(hWnd, hRgn);
    return SetWindowRgn_Original(hWnd, hRgn, bRedraw);
  }
  const bool ownCall = IsOwnTaskbarRegionCallTai(hWnd, hRgn);
  if (!ownCall && !g_unloading) {
    hRgn = FitWindowsTaskbarRegionTai(hWnd, hRgn);
  }
  const int result = SetWindowRgn_Original(hWnd, hRgn, bRedraw);
  // Fork addition: see ClearTaskbarWindowSurfaceTai. The mod's own calls do it
  // themselves, also when this hook isn't set.
  DWORD processId = 0;
  if (result && !ownCall && hWnd &&
      GetWindowThreadProcessId(hWnd, &processId) &&
      processId == GetCurrentProcessId() && IsTaskbarWindowClassTai(hWnd)) {
    ClearTaskbarWindowSurfaceTai(hWnd);
  }
  return result;
}
// Fork addition. Since 1.5.271 this fork has its own mod ID,
// taskbar-dock-like-vo; it used to share taskbar-dock-like with the original
// TAI. Pasting the new code over an installed copy in Windhawk's editor moves
// that copy to the new ID, but a copy made with "Create a new mod" runs beside
// the old one, and the two would fight over every hook and taskbar property.
// So stay unloaded while a copy under the old ID is installed and enabled.
// Only a regular Windhawk install keeps its mods in the registry; a portable
// one is not checked.
bool IsOldTaiModEnabledTai() {
  if (wcscmp(WH_MOD_ID, L"local@taskbar-dock-like") == 0) {
    return false;
  }
  HKEY key;
  if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                    L"SOFTWARE\\Windhawk\\Engine\\Mods\\local@taskbar-dock-like",
                    0, KEY_QUERY_VALUE | KEY_WOW64_64KEY,
                    &key) != ERROR_SUCCESS) {
    return false;
  }
  DWORD disabled = 0;
  DWORD size = sizeof(disabled);
  const LSTATUS status =
      RegQueryValueExW(key, L"Disabled", nullptr, nullptr,
                       reinterpret_cast<LPBYTE>(&disabled), &size);
  RegCloseKey(key);
  return status != ERROR_SUCCESS || disabled == 0;
}
// Fork addition: besides the shell, Explorer runs short-lived helper
// processes, for example to open an app from shell:AppsFolder or to host
// folder windows, and they exit within a minute. The mod has nothing to do
// there, but it hooked them and started its threads. So a process started with
// arguments while another explorer.exe owns the taskbar is skipped. The shell
// is started without arguments, so it isn't skipped even if it sees the old
// shell's taskbar for a moment after that one was killed. Some helpers have
// no arguments either; they still load the mod.
bool IsExplorerHelperProcessTai() {
  PCWSTR args = GetCommandLineW();
  // Skip the program path, quoted or not.
  if (*args == L'"') {
    PCWSTR closingQuote = wcschr(args + 1, L'"');
    args = closingQuote ? closingQuote + 1 : L"";
  } else {
    while (*args && *args != L' ' && *args != L'\t') {
      args++;
    }
  }
  while (*args == L' ' || *args == L'\t') {
    args++;
  }
  if (!*args) {
    return false;
  }
  HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
  DWORD taskbarProcessId = 0;
  return taskbar && GetWindowThreadProcessId(taskbar, &taskbarProcessId) &&
         taskbarProcessId != GetCurrentProcessId();
}
BOOL Wh_ModInit() {
  Wh_Log(L"======================================================");
  if (IsExplorer() && IsExplorerHelperProcessTai()) {
    Wh_Log(L"Not loading: this explorer.exe is a helper process, not the shell");
    return FALSE;
  }
  if (IsOldTaiModEnabledTai()) {
    Wh_Log(L"Not loading: TAI under its old mod ID (taskbar-dock-like) is "
           L"installed and enabled. Remove or disable it in Windhawk, then "
           L"turn this mod off and on.");
    return FALSE;
  }
  HMODULE moduleUser32 = GetModuleHandleW(L"user32.dll");
  if (moduleUser32) {
    auto pSetWindowPos = (SetWindowPos_t)GetProcAddress(moduleUser32, "SetWindowPos");
    if (pSetWindowPos) {
      if (WindhawkUtils::SetFunctionHook(pSetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original)) {
        Wh_Log(L"Successfully hooked SetWindowPos");
      } else {
        Wh_Log(L"Failed to hook SetWindowPos");
      }
    } else {
      Wh_Log(L"Failed to get address of SetWindowPos");
    }
  } else {
    Wh_Log(L"Failed to load user32.dll");
  }
  if (!IsExplorer()) {
    g_PartialMode = true;
    Wh_Log(L"Not explorer.exe; setting g_PartialMode to true");
    // Fork addition: see RecordStartMenuFrameFromRegionTai.
    if (moduleUser32 && IsStartMenuProcessTai()) {
      auto pSetWindowRgn =
          (SetWindowRgn_t)GetProcAddress(moduleUser32, "SetWindowRgn");
      if (!pSetWindowRgn ||
          !WindhawkUtils::SetFunctionHook(pSetWindowRgn, SetWindowRgn_Hook,
                                          &SetWindowRgn_Original)) {
        Wh_Log(L"Failed to hook SetWindowRgn");
      }
    }
    // StartDocked.dll
    HMODULE moduleStartDocked = GetModuleHandle(L"StartDocked.dll");
    if (moduleStartDocked) {
      WindhawkUtils::SYMBOL_HOOK StartDockedDll_hook[] = {{{LR"(private: void __cdecl StartDocked::StartSizingFrame::UpdateWindowRegion(class Windows::Foundation::Size))"}, &StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original, StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Hook}};
      // Fork addition: not fatal, so the SetWindowRgn hook above stays. The
      // redesigned Start menu doesn't use this code (see
      // StartMenuFrameRecordTai).
      if (!HookSymbolsTai(moduleStartDocked, StartDockedDll_hook,
                          ARRAYSIZE(StartDockedDll_hook))) {
        Wh_Log(L"Failed to hook StartDocked.dll");
      }
    }
    return true;
  }
  g_unloading = false;
  g_worker_threads_stopping = false;
  // Fork addition: see TaskbarRevealZoneTai.
  if (moduleUser32) {
    auto pSetWindowRgn =
        (SetWindowRgn_t)GetProcAddress(moduleUser32, "SetWindowRgn");
    if (!pSetWindowRgn ||
        !WindhawkUtils::SetFunctionHook(pSetWindowRgn, SetWindowRgn_Hook,
                                        &SetWindowRgn_Original)) {
      Wh_Log(L"Failed to hook SetWindowRgn");
    }
  }
  InitMinimizeAnimationCorrectionTai();
  ArmInitialExplorerStyleApplyDelay();
  if (!Wh_ModInitTBIconSize()) {
    Wh_Log(L"Wh_ModInitTBIconSize failed");
    UninitMinimizeAnimationCorrectionTai();
    return FALSE;
  }
  if (!Wh_ModInitStartButtonPosition()) {
    Wh_Log(L"Wh_ModInitStartButtonPosition failed");
    UninitMinimizeAnimationCorrectionTai();
    return FALSE;
  }
  // Fork addition: see CActionCenterExperienceManager_GetViewPosition_Hook.
  HookNotificationCenterViewPositionIfLoadedTai();
  return TRUE;
}
void Wh_ModAfterInit() {
  if (g_PartialMode) {
    g_lastRecordedStartMenuWidth = Wh_GetIntValue(L"lastRecordedStartMenuWidth", g_lastRecordedStartMenuWidth);
    return;
  }
  Wh_ModAfterInitTBIconSize();
  ResetGlobalVars();
  LoadSettingsTBIconSize();
  LoadSettingsStartButtonPosition();
  UpdateGlobalSettings();
  ScheduleInitialExplorerStyleApply();
  // Fork addition: see CActionCenterExperienceManager_GetViewPosition_Hook.
  StartNotificationCenterHookWaitTai();
  // Fork addition: see g_explorerPopupWatcherThreadTai.
  StartExplorerPopupWatcherTai();
}
void Wh_ModBeforeUninit() {
  if (g_PartialMode) {
    return;
  }
  // Fork addition: see CActionCenterExperienceManager_GetViewPosition_Hook.
  StopNotificationCenterHookWaitTai();
  // Fork addition: see g_explorerPopupWatcherThreadTai.
  StopExplorerPopupWatcherTai();
  // Fork addition: see RunModuleHooksTai.
  JoinModuleHookWorkersTai();
  g_unloading = true;
  CleanupDebounce();
  UninitMinimizeAnimationCorrectionTai();
  Wh_ModBeforeUninitTBIconSize();
  Wh_ModBeforeUninitStartButtonPosition();
  // Fork addition: see StartMenuFrameRecordTai.
  RestoreStartMenuPlacementTai();
  RefreshSettings();
  HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
  if (hTaskbarWnd && IsWindow(hTaskbarWnd)) {
    // Fork addition: like ApplySettings, plus the restore of the tray item's
    // transform (see TrayItemTransformTrackerTai), of the background fill
    // (see BackgroundFillOriginalTai) and of the tray sizes (see
    // TrayOriginalTai) in the same taskbar thread callback, so no frame is
    // drawn in between.
    RunFromWindowThread(
        hTaskbarWnd,
        [](void*) {
          ApplySettingsFromTaskbarThread();
          // Fork addition: see RequestTaskbarPassTai.
          StopTaskbarPassTimersTai();
          RestoreTrayItemTransformsTai();
          RestoreTaskButtonIconsTai();
          RestoreBackgroundFillOriginalsTai();
          // Both tray sizes count as 0 while the mod unloads.
          RestoreTrayPropertiesTai();
          g_trayOriginalsTai.reset();
        },
        nullptr);
  }
}
void Wh_ModUninit() {
  if (g_PartialMode) {
    return;
  }
  // Fork addition: see RunModuleHooksTai. A module can still load between
  // Wh_ModBeforeUninit and the removal of the LoadLibraryExW hook.
  JoinModuleHookWorkersTai();
  // Fork addition: belt-and-braces, it is stopped in Wh_ModBeforeUninit.
  StopExplorerPopupWatcherTai();
  // Fork addition: belt-and-braces. Do not rely on a final g_unloading
  // ApplyStyle pass reaching the region update -- it has several earlier
  // return paths.
  ClearAllTaskbarWindowRegionsTai();
  UninitMinimizeAnimationCorrectionTai();
  CleanupDebounce();
  Wh_ModUninitTBIconSize();
  ResetGlobalVars();
  ClearTaskbarStates();
  ClearLanguageIndicatorCentersTai();
  {
    std::lock_guard<std::recursive_mutex> settingsLock(g_settingsMutex);
    g_settings.compiledDividedAppPatterns.clear();
  }
  Wh_Log(L"... detached");
}