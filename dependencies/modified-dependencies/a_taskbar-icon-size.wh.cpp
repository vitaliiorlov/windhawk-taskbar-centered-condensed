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