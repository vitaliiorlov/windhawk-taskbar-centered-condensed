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
