# ziatracer

## Interactive camera

The `interactive-camera` branch provides a low-resolution X11 viewer:

```bash
make interactive
./interactive
```

- `W`, `A`, `S`, `D`: move the camera
- Mouse: look around
- `Esc`: quit

The viewer renders at 320x180 with one sample per pixel and a maximum
of eight ray bounces. It requires X11 development headers and links with
`libX11`.