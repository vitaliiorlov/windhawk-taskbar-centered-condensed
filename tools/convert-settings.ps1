# Brings the settings of a TAI build before 1.5.295 over to the new ones.
#
# 1.5.295 sorted the settings into groups, which gave them new names, so after
# the update they start at their defaults. The old values are still stored. This
# script reads them and copies them as text with the new names. It changes
# nothing itself. After running it, in Windhawk:
#
#   open the mod, Settings, Textual mode, replace everything with the copied
#   text, Save settings
#
# Update the mod first: saving the text drops the old values, and an older
# build doesn't know the new names.

$mods = 'local@taskbar-dock-like-vo', 'local@taskbar-dock-like'
$old = $null
foreach ($mod in $mods) {
    $stored = Get-ItemProperty -LiteralPath "HKLM:\SOFTWARE\Windhawk\Engine\Mods\$mod\Settings" -ErrorAction SilentlyContinue
    if ($null -ne $stored.TaskbarHeight) {
        $old = $stored
        break
    }
}
if (-not $old) {
    Write-Host 'No settings of an earlier TAI build are stored here.'
    return
}

# An old value, or its default in a build that didn't have the setting yet.
function Get-OldValue($name, $default) {
    $value = $old.$name
    if ($null -eq $value) { $default } else { $value }
}

# Two settings each became one list.
$style = 'floating'
if (Get-OldValue FlatTaskbarBottomCorners 0) { $style = 'docked' }
if (Get-OldValue FullWidthTaskbarBackground 0) { $style = 'fullWidth' }

$blur = Get-OldValue TaskbarBackgroundBlurAmount 30
$tint = Get-OldValue TaskbarBackgroundTint 0
$inversion = Get-OldValue TaskbarBackgroundInversion 10
$background = 'blur'
if ((Get-OldValue DisableCustomBlurBackground 0) -or $blur -eq 0 -or $tint -ge 100 -or $inversion -ge 100) {
    $background = 'solid'
}
if (-not (Get-OldValue CustomizeTaskbarBackground 1)) { $background = 'none' }

$notificationCenter = 'taskbar'
if (Get-OldValue NotificationCenterPrimaryOnly 0) { $notificationCenter = 'primaryOnly' }
if (-not (Get-OldValue MoveFlyoutNotificationCenter 1)) { $notificationCenter = 'windows' }

# The tray sizes had a switch of their own; now 0 is Windows' own size.
$trayIconSize = $trayButtonSize = 0
if (Get-OldValue StyleTrayArea 0) {
    $trayIconSize = [Math]::Max(15, (Get-OldValue TrayIconSize 15))
    $trayButtonSize = [Math]::Max(20, (Get-OldValue TrayButtonSize 30))
}

$position = 'island'
if ((Get-OldValue TaskItemsAlignment '') -eq 'center') { $position = 'center' }

$dividerSide = 'right'
if ((Get-OldValue AppsDividerAlignment '') -eq 'left') { $dividerSide = 'left' }

$color = '{ThemeResource CardStrokeColorDefaultSolid}'
$new = [ordered]@{
    Size = [ordered]@{
        TaskbarHeight = Get-OldValue TaskbarHeight 74
        TaskbarWidthPercent = Get-OldValue TaskbarWidthPercent 0
        TaskbarStyle = $style
        TaskbarOffsetY = Get-OldValue TaskbarOffsetY 6
        TaskbarCornerRadius = Get-OldValue TaskbarCornerRadius 22
        TaskbarBackgroundHorizontalPadding = Get-OldValue TaskbarBackgroundHorizontalPadding 2
    }
    Buttons = [ordered]@{
        TaskItemsAlignment = $position
        TaskbarIconSize = Get-OldValue TaskbarIconSize 42
        TaskbarButtonSize = Get-OldValue TaskbarButtonSize 72
        TaskButtonCornerRadius = Get-OldValue TaskButtonCornerRadius 18
    }
    Tray = [ordered]@{
        TrayTaskGap = Get-OldValue TrayTaskGap 10
        TrayIconSize = $trayIconSize
        TrayButtonSize = $trayButtonSize
        IgnoreShowDesktopButton = Get-OldValue IgnoreShowDesktopButton 0
    }
    Background = [ordered]@{
        BackgroundStyle = $background
        TaskbarBackgroundOpacity = Get-OldValue TaskbarBackgroundOpacity 100
        TaskbarBackgroundFallbackColor = Get-OldValue TaskbarBackgroundFallbackColor $color
        TaskbarBackgroundBlurAmount = $blur
        TaskbarBackgroundTint = $tint
        TaskbarBackgroundTintColor = Get-OldValue TaskbarBackgroundTintColor $color
        TaskbarBackgroundLuminosity = Get-OldValue TaskbarBackgroundLuminosity 20
        TaskbarBackgroundTintSaturation = Get-OldValue TaskbarBackgroundTintSaturation 200
        TaskbarBackgroundInversion = $inversion
    }
    Lines = [ordered]@{
        TaskbarBorderThickness = Get-OldValue TaskbarBorderThickness 8
        TaskbarBorderColorHex = Get-OldValue TaskbarBorderColorHex '#ffffff'
        TaskbarBorderOpacity = Get-OldValue TaskbarBorderOpacity 10
        TrayAreaDivider = Get-OldValue TrayAreaDivider 0
        DividedAppNames = Get-OldValue DividedAppNames ''
        AppsDividerAlignment = $dividerSide
        AppsDividerThickness = Get-OldValue AppsDividerThickness 8
        AppsDividerVerticalScale = Get-OldValue AppsDividerVerticalScale 40
    }
    Flyouts = [ordered]@{
        MoveFlyoutStartMenu = Get-OldValue MoveFlyoutStartMenu 1
        StartMenuOnActiveMonitor = Get-OldValue StartMenuOnActiveMonitor 1
        NotificationCenter = $notificationCenter
        MoveFlyoutControlCenter = Get-OldValue MoveFlyoutControlCenter 1
        MoveTrayContextMenus = Get-OldValue MoveTrayContextMenus 1
        MoveFlyoutKeyboardLayout = Get-OldValue MoveFlyoutKeyboardLayout 1
        AlignFlyoutInner = Get-OldValue AlignFlyoutInner 1
    }
    AutoHide = [ordered]@{
        AutoHideShowUnderTaskbarOnly = Get-OldValue AutoHideShowUnderTaskbarOnly 1
        AutoHideOnlyWhenCovered = Get-OldValue AutoHideOnlyWhenCovered 1
    }
}

$lines = foreach ($group in $new.Keys) {
    "${group}:"
    foreach ($name in $new[$group].Keys) {
        $value = $new[$group][$name]
        if ($value -is [string]) { $value = "'" + $value.Replace("'", "''") + "'" }
        "  ${name}: $value"
    }
}
$lines += "LogFlyoutPlacement: $(Get-OldValue LogFlyoutPlacement 0)"
$lines -join "`r`n" | Set-Clipboard

Write-Host "Copied the settings of $mod. In Windhawk, open the mod, Settings,"
Write-Host 'Textual mode, replace everything with the copied text, Save settings.'
