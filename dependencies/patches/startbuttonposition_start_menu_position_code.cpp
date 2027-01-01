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
