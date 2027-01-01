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