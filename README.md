# Chromium scrollbar fix

Chromium's scrollbars are severely lacking compared to Firefox's: you cannot just click anywhere on the track expecting the handle to jump there immediately and remain in a dragged state. This feature is essential for me, as I am used to being able to flick my mouse to the right and grab the scrollbar immediately from any position, without having to aim vertically for the handle.

There are issues open about this for several Chromium-based browsers:
- [Helium](https://github.com/imputnet/helium/issues/202)
- [Brave](https://community.brave.app/t/the-click-behavior-of-the-scrollbar/605250)
- [Thorium](https://github.com/Alex313031/thorium/issues/1018)
- [Opera](https://forums.opera.com/topic/9884/is-there-scroll-to-click-capability-in-opera)
- [Chrome (macOS)](https://support.google.com/chrome/thread/48602544/click-to-jump-on-feature-scrollbar-not-working?hl=en)

Until this changes, this Hyprland plugin fixes it at the compositor level. Chromium already implements the behavior described above when you hold Shift while clicking anywhere on the scrollbar. This plugin makes use of that by allowing you to set a region in the browser window which will have regular left mouse clicks reported as Shift+click.

The configuration is as follows:

```lua
if hl.plugin.scrollbar_fix then
    hl.plugin.scrollbar_fix.rule({
        app = "vivaldi-stable", -- case-sensitive app ID shown as 'class' in 'hyprctl clients'
        scrollbar_width = 17, -- number of pixels from the right edge of the window that the scrollbar occupies
        gap_top = 80, -- number of pixels from the top edge of the window to the beginning of the scrollbar (tabs, address bar, bookmarks, scrollbar arrow icon)
        gap_bottom = 15, -- number of pixels from the bottom edge of the window to the end of the scrollbar (scrollbar arrow icon)
        gaps_fullscreen = 15, -- number of pixels from both top and bottom edges of the screen when the browser enters fullscreen (only scrollbar arrow icons)
        edge_margins = { right = 1, bottom = 1 }, -- optional, empty by default, see below
    })
end
```

You can have different rules for different browsers. The coordinates are relative to the app window, so it works even when the browser is floating or tiled alongside other apps.

`edge_margins` is for browsers that ignore the mouse at the very edges of the window. For each side, it sets how many pixels away from that edge the reported mouse position is kept: with `top = 3`, moving, clicking or scrolling anywhere in the top 3 pixels reaches the browser as if it happened 3 pixels from the top. Another way to achieve this is to use Hyprland's `hotspot_padding`, but it is applied globally to every app and restricts the actual cursor movement (you cannot select the whole screen for a screenshot, for example).

To get the scrollbar always showing in any Chromium-based browser, use this flag:

Overlay Scrollbars - Enabled classic (always show)

## Build and load

The plugin always follows the latest release of Hyprland (updated within a week of a new release if needed).

Build it yourself with:

```sh
make
hyprctl plugin load "$PWD/libscrollbar_fix.so"
```

Using hyprpm:

```sh
hyprpm update
hyprpm add https://github.com/pakhromov/hyprland-scrollbar-fix-chromium
hyprpm enable scrollbar_fix
```

To load it on every start, add one of these to `hyprland.lua`:

```lua
hl.on("hyprland.start", function()
    hl.exec_cmd("hyprpm reload") -- if installed with hyprpm
    -- hl.exec_cmd("hyprctl plugin load /path/to/libscrollbar_fix.so") -- if built manually
end)
```
