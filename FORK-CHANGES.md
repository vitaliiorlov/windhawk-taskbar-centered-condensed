# What's different from upstream

Everything this fork, [vitaliiorlov/windhawk-taskbar-centered-condensed](https://github.com/vitaliiorlov/windhawk-taskbar-centered-condensed),
adds to or fixes in upstream TAI,
[DarkionAvey/windhawk-taskbar-centered-condensed](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed).
See the [README](README.md) for installing and building.

## Added

1. **The clickable taskbar area matches the visible island.**
   Upstream condenses the taskbar visually, but `Shell_TrayWnd` itself stays
   full monitor width, so right-clicks (and the "Task Manager / Taskbar
   settings" menu) land on the empty strips either side. This fork uses
   `SetWindowRgn` so the OS only routes mouse input to pixels inside the
   island. The clip is driven by the post-scale island bounds, so it tracks
   the island when upstream shrinks it on overflow, and reaches a pixel past
   each end of the island, whose edges seldom fall on a pixel boundary, so
   the border is never cut off at any display scale. While an auto-hidden
   taskbar is off screen the clip keeps to the island's width, so only the
   edge under the island brings it back (see 7). Also proposed upstream as
   [PR #19](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed/pull/19).

2. **The Notification Center can be moved on the main display only.**
   On the other monitors it then opens where Windows puts it. Upstream has an
   on/off toggle for the Notification Center but nothing that scopes it by
   monitor. Controlled by the `Flyouts.NotificationCenter` setting
   (`primaryOnly`; `taskbar`, every monitor, by default).

3. **Flyout placement can be mirrored to a log file.**
   With the `LogFlyoutPlacement` setting on (off by default), one line per
   flyout open is appended to `windhawk_popup_log.txt` under `%TEMP%`, so
   multi-monitor and mixed-DPI placement can be diagnosed without attaching
   DebugView. The Start menu, Search and Notification Center lines show
   where Windows put the window and where it was moved; repairs to a taskbar
   (see 14) are logged there too. At 1 MB the file is renamed
   `windhawk_popup_log.old.txt` and a new one is started.

4. **The keyboard layout flyout opens above the language indicator.**
   Clicking the language indicator (or pressing Win+Space) opens a flyout
   that Windows centres on the tray's stock position at the right edge of
   the screen, far from the island. This fork re-centres it on the language
   indicator as the flyout is positioned, on whichever monitor Windows opens
   it, clamped to that monitor's work area. Controlled by the
   `Flyouts.MoveFlyoutKeyboardLayout` setting (on by default).

5. **The taskbar's right-click menus open at the island.**
   Windows anchors the menus of the clock and the system icons (network,
   volume, battery, language) to the right edge of the screen and, once
   the Start menu is moved to the island, the Start button's to the left
   edge. This fork moves those anchors as far as the flyouts beside them
   move (`ContextMenuPositionHelper` in `SystemTray.dll`,
   `GetLeadingStartFlyoutPosition` in `Taskbar.View.dll`), so the menus
   open at the island's ends, and keeps one-item tray menus such as the
   battery's above the taskbar instead of over it. Tray menus follow the
   `Flyouts.MoveTrayContextMenus` setting (on by default), the Start
   button's follows `Flyouts.MoveFlyoutStartMenu`.

6. **The Win key opens Start on the monitor in use.**
   Windows opens the Start menu on the main display when it is opened with
   the Win key (or Ctrl+Esc), whichever monitor is being worked on; only a
   taskbar's Start button opens it elsewhere. This fork has Windows open it
   on the monitor of the window in focus, or the one under the mouse when
   the desktop or a taskbar has focus, the way a Start button click does
   (`ImmersiveMonitorHelper::AdjustMonitorConnectedIfNeeded` in
   `twinui.pcshell.dll`), so it is laid out there properly. Controlled by
   the `Flyouts.StartMenuOnActiveMonitor` setting (on by default).

7. **An auto-hidden taskbar comes back only from under the island.**
   Windows keeps a 2px sliver of an auto-hidden taskbar on the screen and
   brings the taskbar back when the mouse touches it. The taskbar window is
   as wide as the monitor, so with the island in the middle, reaching the
   bottom edge anywhere, even in a far corner, brought it up. This fork
   cuts the hidden taskbar's window region to the island, so only the edge
   under the island brings it back and the rest of the edge is left to the
   windows behind it. Windows' own clip, which keeps a hidden taskbar off a
   neighbouring monitor, is kept. The *Edge detection* option of "Taskbar
   Auto-Hide Instant Show" brings the taskbar up from anywhere on the edge
   by itself, so leave it off to use this. Controlled by the
   `AutoHide.AutoHideShowUnderTaskbarOnly` setting (on by default).

8. **The task buttons can sit on the screen's centre.**
   Upstream packs the task buttons at the island's left edge, next to the
   tray. With `center` they sit on the screen's centre, as with Windows' own
   Center alignment, and the bar's spare width (see 9) is split evenly on
   both sides of them. At the automatic width the bar is just the buttons
   and the tray, so it sits a little right of the screen's centre; near the
   screen's right edge it grows to the left only, and a full-width bar looks
   like Windows' own taskbar. The Start and Search menus open from the
   buttons. Contributed by [Haddy18](https://github.com/Haddy18).
   Controlled by the `Buttons.TaskItemsAlignment` setting (`island`, the left
   edge, by default).

9. **The bar's width can be a share of each screen's.**
   Upstream sizes the island from its content: the buttons, the tray and
   `Tray.TrayTaskGap`. A percentage set here pins the bar's width to that
   share of each screen's width instead, with the tray at its right end, so the
   bar looks alike on screens of different sizes and display scales: 75
   gives three quarters of every screen. The bar never gets narrower than
   its buttons and tray, and at 100 it stops a pixel inside the screen's
   edge, so the island isn't shrunk for it at any display scale. The bar's
   background reaches its right end however wide it is: the background
   Windows draws stopped at the edge of the surface the mod lays the
   buttons out on, which a wide bar with its buttons at the left edge
   reached past, leaving the rest of the bar see-through. Contributed by
   [Haddy18](https://github.com/Haddy18), as a width in pixels. Controlled
   by the `Size.TaskbarWidthPercent` setting (0, the automatic width, by
   default).

10. **The settings are in groups.**
    Upstream shows its settings as one long list. This fork sorts them by
    what they change (size and shape, buttons, tray, background, border and
    dividers, flyouts, auto-hide), with shorter texts. Switches that only
    made sense together are one list each now: the taskbar's style
    (floating, on the screen edge, or across the whole screen), the
    background's (blurred glass, a solid color, or left to Windows or
    another mod) and where the Notification Center opens. The switch for the
    tray sizes is gone: a size of 0 is Windows' own, and setting a size back
    to 0, or turning the mod off, brings Windows' size back at once, which
    used to take a restart of Explorer. Ranges, sliders and color pickers
    are there for Windhawk 2.0. The groups gave the settings new names, see
    [New setting names](README.md#new-setting-names-since-15295) in the
    README for keeping values from before 1.5.295.

## Fixed

11. **The system tray lines up with the island on Windows 11 25H2.**
    On 25H2 the clock, battery, volume and language indicator sat above or
    below the app icons by exactly `Size.TaskbarOffsetY`, and came back that
    way after every Explorer restart
    ([upstream issues #26](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed/issues/26)
    and [#30](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed/issues/30)).
    The tray frame is shorter than the offset-expanded taskbar and relied on
    XAML centring it implicitly, which 25H2 stopped doing; the fork pins its
    vertical alignment to centre on every pass.

12. **The mod loads on the September 2026 Windows update.**
    Build 26100.9549 / 26200.9550 added a parameter to
    `CTaskBand::_UpdateItemIcon` in `taskbar.dll`, and the mod, whose hook
    only knew the old signature, stopped loading
    ([upstream issue #34](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed/issues/34)).
    The hook is optional, so a future change costs one layout trigger rather
    than the whole mod. The October 2026 preview update (26100.9818 /
    26200.9818) was such a change: it renamed the parameter's element type
    from `TaskbarIcon::Variant` to `TaskbarIcon::IconMetrics`. The hook
    accepts all three signatures.

13. **The Notification Center opens beside the island from the first click.**
    Upstream moves the clock and calendar flyout as Explorer reveals it, and
    recognises it by its window title. On the first open after Explorer
    starts, the window is revealed before it has a size or that title, so it
    opened at the right edge of the screen. This fork also shifts the
    position Explorer computes for the flyout
    (`CActionCenterExperienceManager::GetViewPosition` in `twinui.pcshell.dll`),
    so every open lands where upstream's code puts the later ones. Follows
    the `Flyouts.NotificationCenter` setting.

14. **Taskbars on several monitors are kept apart, and survive display changes.**
    Each taskbar is matched to its monitor by the `TaskbarMonitor` property
    Explorer sets on it, not by where its window happens to be: an
    auto-hidden taskbar parked over the monitor below it was styled and
    clipped as that monitor's taskbar, cutting the island off
    ([upstream issue #32](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed/issues/32)).
    A monitor plugged back in, or taking over as the main display, starts
    from fresh taskbar state instead of the previous taskbar's. The taskbar
    lookup no longer crashes Explorer when a display change catches a
    taskbar before its frame exists. A secondary taskbar that Windows sets
    up while the primary one is auto-hidden, which Windows leaves invisible
    (`TaskbarHost::Start_System` takes the primary taskbar's state), is
    shown. And the Start menu and the Notification Center, which Windows
    lays out for the monitor it opens them on, are no longer moved to the
    monitor of whichever taskbar the cursor is over, which drew the Start
    menu part-way across the wrong monitor; Search still follows the
    taskbar whose Search button was clicked.

15. **The running-app underline sits below the icon, not behind it.**
    Windows keeps a task button's underline a fixed distance up from the
    button's bottom edge and centres the icon, so a bigger icon or a shorter
    taskbar put the underline behind the icon's bottom edge. The icon is
    drawn on top, so the short grey underline of an app in the background
    disappeared entirely. Where they would overlap, the fork moves the
    underline down to just below the icon, still inside the button's
    highlight, and makes it thinner when the room is tight; with no room at
    all (an icon about as tall as the highlight) it draws the underline over
    the icon rather than hide it. It is measured from the button's layout,
    so it follows the taskbar height, icon size and button size settings at
    any display scale. The progress bar some apps show on their button gets
    the same move.

16. **Start no longer freezes waiting on a flyout.**
    Start could freeze until Explorer was restarted, mostly on opening
    Settings from it. Just before Explorer shows the Start menu, Search or
    the Notification Center, the mod moves the window, which belongs to
    another process, and `SetWindowPos` waits, with no time limit, for that
    process to handle the move. When it didn't, for example while it was
    suspended, the Explorer thread that shows Start and launches apps was
    stuck with it. The fork now queues the move, as Windows does for these
    windows, and gives the flyout at most 250 ms to catch up before it is
    shown. Builds since September 2026 also moved each flyout as it hid, to
    where it already was, on every Start close and app launch; hiding
    flyouts are left alone again, as in upstream TAI. And the mod's
    `SetWindowPos` hook, which sees every window move in Explorer, now
    reads settings and process names only for the windows it changes.

17. **Explorer's helper processes no longer crash on exit.**
    Explorer starts short-lived helper processes, for example to open an
    app from `shell:AppsFolder` or to host folder windows, and the mod
    loaded into each one. A `std::thread` still joinable at exit ends the
    process with `std::terminate`, so every helper exit was logged as a
    crash: about 200 `Application Error` events a month for `explorer.exe`,
    module `libc++.whl`, code `0x40000015`, each with a crash dump. The
    shell itself was not affected. The mod's worker threads are now plain
    Windows threads, and a helper started with arguments while another
    Explorer owns the taskbar skips the mod altogether.

18. **Explorer no longer hangs on its first start after a Windows update.**
    When an update replaces the taskbar's DLLs, Windhawk has to download
    their symbols for this mod from Microsoft before it can hook them, since
    Windhawk's online symbol cache only covers mods from its catalog; the
    October 2026 preview update needed about 185 MB. The DLLs Explorer loads
    after the mod, `Taskbar.View.dll`, `SystemTray.dll` and
    `SearchUx.UI.dll`, were hooked on the thread loading them, mostly the
    taskbar's, so Explorer hung until the downloads were done. Restarting it
    started them over, so it could hang on every start. The fork hooks those
    DLLs on a worker thread and lets the loading thread wait for it for at
    most a second. With the symbols downloaded nothing changes; until then
    Explorer runs with Windows' own taskbar sizes, and the taskbar is
    restyled as soon as the hooks are in.

19. **Explorer no longer re-reads symbol files on every start.**
    Windhawk caches the symbols a mod looks up, one entry per DLL, but a
    lookup that misses replaces the entry with its own symbols. The mod
    looks up symbols in `taskbar.dll`, `Taskbar.View.dll`, `SystemTray.dll`
    and `twinui.pcshell.dll` from two or three places each, so the lookups
    kept replacing each other's entries, and every Explorer start parsed
    those symbol files again, the largest 50 MB. Each lookup now includes
    the symbols of the earlier lookups on its DLL, so the cache holds them
    all.

20. **The Start button's hooks are set when Explorer starts with the mod on.**
    Both bundled mods hooked `LoadLibraryExW` to catch `Taskbar.View.dll`
    loading, but Windhawk lets a mod hook a function only once and refused
    the second hook. So whenever Explorer started with the mod already
    enabled, as at every sign-in, the Start button code's `Taskbar.View.dll`
    hooks were not set, among them the placement of the Start button's
    right-click menu (see 5); they worked only after the mod was turned on
    in a running Explorer. The two now share one hook.

21. **The mod loads when Microsoft is late with a Windows update's symbols.**
    Windhawk finds the functions the mod hooks in the symbol files that
    Microsoft publishes for each Windows build. The November 2026 update
    (26100.9974 / 26200.9974) arrived before its symbol files did, so the
    mod couldn't load and left Windows' own taskbar. The mods from
    Windhawk's catalog kept working, from symbols that Windhawk's
    [symbol cache project](https://github.com/ramensoftware/windhawk-mod-symbol-cache)
    ported from the previous build, but Windhawk only looks those up for
    its catalog. A workflow in this repository now copies the ported symbols
    this mod needs to its `symbol-cache` branch, checking every hour, and
    the mod has Windhawk look there before it downloads symbols from
    Microsoft (see [Symbol cache](README.md#symbol-cache) in the README). For a Windows build that isn't
    there, the usual case, that costs one small request to GitHub.

22. **The mod works with Windows' new taskbar layout.**
    Windows 11 is switching to a new taskbar layout as a staged rollout, so
    it can turn up after a restart with no update installed, as it did on
    build 26200.10075. The taskbar frame is now the root of the taskbar's
    XAML, and the system tray is the last item of the row that holds the app
    buttons. The mod looked for both where they used to be, found neither,
    and left Windows' own taskbar
    ([upstream issue #40](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed/issues/40)).
    The fork finds them in either layout. In the new one it leaves the tray
    out of the app buttons' sizing and styling, and, as m417z's taskbar mods
    do, it removes the link Windows sets between the tray and the frame,
    so the tray moves and shrinks with the island. Windows puts the tray at
    the end of the row, which the mod widens or narrows each time a window
    opens or closes, so after every layout pass the fork offsets the tray
    back by that much, and the tray stays where the island needs it.

    Turning the mod off now gives back Windows' taskbar background. The
    mod's background replaces the fill of Windows' background, and on unload
    it cleared the fill so that Windows' own would come back. That works
    when Windows sets the fill in a template, but the new layout sets it on
    the element itself, so the taskbar was left see-through, even with the
    background left to Windows (`Background.BackgroundStyle`), when the mod
    had never replaced the fill. The fork saves the fill and its opacity
    before replacing them and on unload puts back exactly those, and leaves
    a fill it never replaced alone.

23. **App icons no longer go missing after a virtual desktop switch.**
    With Windows' new taskbar layout (see 22), the button of a running app
    often came back from a virtual desktop switch without its icon: the
    button was there and worked, but its image wasn't drawn. Windows' own
    taskbar does the same with the mod off; pinned apps that stay on every
    desktop weren't affected. Hiding an icon for a moment makes Windows draw
    it, which is how yezhiyi9670's *Taskbar Disappearing Icon Fix* mod
    handled a similar bug on earlier Windows 11 builds. The fork does that
    each time a button comes back into the row or gets a new icon, hiding
    the icon for two frames. While an app's icon loads, Windows hides the
    icon itself and shows a placeholder, and afterwards puts back the icon's
    earlier visibility. In 1.5.282 that could be the fork's brief hiding, and
    then the button stayed blank, also for every app that reused it later,
    mostly after switches with the taskbar auto-hidden. Since 1.5.283 the
    fork leaves the icon to Windows while the placeholder shows, and gives
    the icon back to any button that shows neither.

24. **No more white strips above the island's ends.**
    Under the island the taskbar window has a surface of its own, which is
    see-through where it's black. White could be left in it beside the
    island, and where the island later reached over it, it showed as white
    strips above the island's ends, in the full window height the fork's
    clip keeps (see 1), until Explorer was restarted. The fork now paints
    that surface black each time a taskbar's clip changes.

25. **Flyouts open at their buttons again after many windows were closed.**
    The mod lays the taskbar's row of buttons out on a surface wider than
    the screen, sized from the buttons in it, so that Windows has room for
    every button. Windows keeps the buttons of closed windows to reuse them,
    parked off screen, and the mod counted those too. So the surface stayed
    as wide as it was with the most windows open: after 50 windows were
    opened and closed, about 2500 wider than the row, until Explorer was
    restarted. Flyouts that Windows places from the buttons' positions then
    opened far from them, such as Task View's desktop previews at the right
    edge of the screen. The fork leaves parked buttons out.

26. **Search no longer gets stuck opening in the screen's top-left corner.**
    Search's window covers the whole screen until Search sizes it to its
    panel, which it does once, the first time it opens. The mod moved the
    window just before it showed, and that move also passed on the size
    it had read. Its move is queued so that Explorer doesn't wait on
    Search, so it could land after Search had sized the window and make it
    cover the screen again. Search never sizes it again, so its panel
    opened in the top-left corner until Search's process restarted. The
    fork now only passes a window's size on when it changes it, and leaves
    a window that still covers the screen where Windows puts it.

27. **New buttons no longer leave an empty slot while many apps open.**
    Windows slides the icon of a new button up into place from below. The
    fork's brief hiding of icons (see 23) also covers new buttons, and when
    it caught an icon as its slide began, the icon could stop below its
    place, where the island cut it off: an empty slot with a sliver of the
    icon at its bottom edge, seen while 50 windows were opening. The fork
    now leaves an icon alone while Windows slides it in, and puts an icon
    back in place if it is still off its place well after its slide should
    have ended. Windows doesn't slide icons in on a virtual desktop switch,
    so the fix for 22 works there as before.

28. **Task View's desktop previews open above the taskbar on every monitor.**
    Hovering Task View opens the previews above the Task View button, at the
    place the taskbar last reported for it. The taskbar reports that place
    when the button moves, as it does on a centered taskbar whenever a
    window opens or closes, and works out where it is on screen from where
    the taskbar window is at that moment. An auto-hidden taskbar is then
    parked below the screen's edge, so a button that moved while its taskbar
    was hidden was reported a taskbar's height too low, and the previews
    opened at the very bottom of the screen, over the taskbar. This was seen
    on a second monitor, whose taskbar stays hidden while the main one is in
    use. While a taskbar is shown, the fork now moves such a place back onto
    the taskbar.

29. **The redesigned Start menu opens at the Start button again.**
    Windows' new Start menu has a window as wide as the screen and draws its
    panel in the middle of it, or at its left with Windows' taskbar
    alignment set to Left. `Flyouts.MoveFlyoutStartMenu` moved that window as
    if it were the panel, which a window as wide as the screen can't do, so
    Start always opened in the middle of the screen wherever the Start button
    was. A part of the mod inside the Start menu's process now records
    where Start draws its panel, and Explorer slides the whole window so the
    panel opens where Search does. The window keeps its size, so Start
    doesn't lay itself out again. Start shows where the panel is only after
    it opens, so the mod remembers it per screen width and display scale
    (not per screen, as Windows renames screens when one is turned off and
    on again). On a screen of a new width or scale, the first open is placed
    by a guess from the last panel remembered, as the panel keeps its size
    and stays in the middle of the window (or at its left). Only the very
    first open, with nothing remembered yet, opens in the middle, and the
    first after the panel changes size is placed for its old size. The
    classic Start menu is placed as before.

30. **The taskbar's blur no longer stays flat grey after Task View's
    previews close.** With the main taskbar auto-hidden, closing the
    desktop previews that open from Task View on a second monitor could
    leave that monitor's taskbar a flat grey until something redrew the
    screen, such as the main taskbar coming back or a screenshot. Windows
    gave the blur black instead of the desktop behind the taskbar, and the
    grey is the blur's colour for black. When one of Explorer's own popups
    closes, the fork now rebuilds each taskbar's blur three times over the
    next second, so it picks up the desktop again.

31. **Windows beside the island no longer hide the taskbar.** With m417z's
    "Taskbar auto-hide when maximized", the taskbar hides when a window
    overlaps it, but for that mod the taskbar is the whole strip along the
    bottom of the screen. So a window in a corner hid the taskbar without
    touching the island. Telegram Desktop's own notifications did, as
    Telegram puts them at the very bottom of the screen, in the right corner
    by default, while the taskbar auto-hides. So could Start, on the screen
    beside the one it opened on, once the fork had moved its window (see 29).
    The fork now gives that mod the island's place instead, so only a window
    that touches the island hides the taskbar. Maximized and full-screen
    windows still hide it. Controlled by the
    `AutoHide.AutoHideOnlyWhenCovered` setting (on by default).

32. **Closing an app no longer cuts off the island's ends.** When the
    island got narrower, the taskbar window was cut to the new width at
    once, while the background, the buttons and the tray were still gliding
    there. So for a moment both ends were cut off square, with half of the
    Start button at one end and part of the clock at the other. The cut now
    waits until the island has finished shrinking. The buttons also start to
    move together with the background instead of a moment later, and closing
    a second app in the meantime no longer makes the island's ends jump.
    Mostly with more than one taskbar, the island could also keep the closed
    app's empty slot, or the Start button could stay cut, until something
    else changed on the taskbar. The fork now checks the row of buttons
    after each layout and follows any change. Since 1.5.295 the background
    and the clock also no longer start a moment after the buttons when two
    apps are closed right after each other.

33. **The taskbar keeps hiding after a monitor drops out and comes back.**
    Some monitors disconnect for a moment, for example while the screens are
    off. When the main one came back, Windows could put two taskbars on it
    for a moment. Only one bar can auto-hide at a screen edge, so Windows
    said "A toolbar is already hidden on this side of your screen" and
    switched auto-hide off, and the taskbar stayed on screen until Explorer
    was restarted. The fork now gives the edge to the main taskbar, and
    auto-hide stays on. If the edge belongs to another program's bar, Windows
    still does what it did before.

Everything else — the island auto-scaling, the WindhawkBlur engine, the
Y-above-taskbar clamp and Notification-Center detection — is upstream's
code, used as-is. Earlier versions of this fork carried their own
popup-placement hook; it was dropped in favour of upstream's, which handles
the same cases more robustly.
