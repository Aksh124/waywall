# Theme

The `theme` section of the configuration table allows you to configure the
appearance of waywall.

## Default values

```lua
local config = {
    theme = {
        background = "#000000ff",
        background_png = "",

        cursor_theme = "",
        cursor_icon = "",
        cursor_size = 0,
        cursor_trail = nil,

        ninb_anchor = "",
        ninb_opacity = 1.0,
    },
}

return config
```

## Colors

Options which take a color accept a hex color code in any of the following
forms, with or without the leading `#`:

  - `#rgb` (e.g. `#6cf`, which is the same as `#66ccff`)
  - `#rgba` (e.g. `#6cfc`, which is the same as `#66ccffcc`)
  - `#rrggbb`
  - `#rrggbbaa`

The alpha component (`a`) sets opacity, where `00` is fully transparent and
`ff` is fully opaque. If it is omitted, the color is fully opaque.

## Background

The `background` or `background_png` option determines the background of the
waywall window. `background_png` specifies the path to a PNG file, otherwise
`background` determines the solid color background. The background is only
visible while the Minecraft window does not occupy the entire waywall window
(e.g. while using Thin BT or boat eye.)

For `background`, you may specify any hex color (see [Colors](#colors)). Different
compositors may handle non-opaque background colors differently, and non-opaque
colors may not appear correctly if waywall is fullscreened.

## Cursor theme

waywall provides three options for configuring the appearance of the cursor:

> `cursor_theme`, `cursor_icon`, `cursor_size`

By default, these options are left unset, and waywall will attempt to
automatically detect and use the cursor settings of your main Wayland session.

The `cursor_theme` option should contain the name of an installed icon theme
(typically in `/usr/share/icons` or `~/.local/share/icons`). The `cursor_icon`
option should point to a valid Xcursor file within the specified theme.

> On some compositors, such as mutter (GNOME), waywall's automatic cursor theme
> detection will fail. waywall attempts to use the `XCURSOR_*` environment
> variables and [`cursor_shape_v1`] protocol for picking a cursor theme, but
> GNOME does not support either of these mechanisms and instead only exposes a
> GNOME-specific DBus interface.

## Cursor trail

The `cursor_trail` option draws a smooth, fading trail behind the cursor.
The trail is only drawn while the cursor is visible (i.e. while in a menu, such
as the inventory), and is hidden while the game has control of the mouse.

The trail is disabled by default. To enable it, provide a table like the
following:

```lua
cursor_trail = {
    color = "#66c2ffcc",
    size = 8,
    duration = 150,
}
```

All of the fields are optional:

  - `color`: a hex color in any of the forms described under [Colors](#colors).
    The alpha component sets the opacity of the newest part of the trail.
    Defaults to `#ffffffa0`.
  - `size`: the width of the newest part of the trail, in pixels. The trail
    gets thinner as it fades out. Defaults to `8`.
  - `duration`: how long each part of the trail stays visible, in milliseconds.
    Defaults to `150`.
  - `enabled`: set to `false` to disable the trail without removing the table.
    Defaults to `true`.

> The trail is drawn whenever the game draws a new frame, so it will update less
> smoothly if the game is running at a low framerate.

## Ninjabrain Bot

There are two options for changing the appearance of Ninjabrain Bot:

> `ninb_anchor`, `ninb_opacity`

If set, the `ninb_anchor` option will cause the Ninjabrain Bot window to be
locked to a specific side or corner of the waywall window. The following are
valid values for `ninb_anchor`:

  - `topleft`
  - `top`
  - `topright`
  - `left`
  - `right`
  - `bottomleft`
  - `bottomright`

If you would like to further customize the position of Ninjabrain Bot, you can
instead provide a table to `ninb_anchor` like the following:

```lua
{
    position = "right",
    x = -10,
    y = 10,
}
```

This will position Ninjabrain Bot 10 pixels to the left of and below the center
of the `right` anchor position. You can omit one or both of `x` and `y`.

<br/>

The `ninb_opacity` option allows you to make the Ninjabrain Bot window
translucent. The default value of `1.0` results in a fully opaque window, while
values between `0.0` and `1.0` will result in varying degrees of translucency.

> The `ninb_opacity` option requires that your compositor supports the
> [`alpha_modifier_v1`] protocol. If it is not supported, the option will have
> no effect.

[`cursor_shape_v1`]: https://wayland.app/protocols/cursor-shape-v1
[`alpha_modifier_v1`]: https://wayland.app/protocols/alpha-modifier-v1
