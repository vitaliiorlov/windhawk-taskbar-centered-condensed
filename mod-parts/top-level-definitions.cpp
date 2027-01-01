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
