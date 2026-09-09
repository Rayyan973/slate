# slate_actual

A CPU rasterizer that renders one indexed cube to an 800×600 RGB PNG.
The demo uses a perspective camera and a flat color per face. The default
view shows a teal front, orange right side and gold top on a dark background.

## Build and run

Use GNU Make and a C++17 compiler. The PNG writer is bundled in
`src/stb_image_write.h` with its original license. No window, GPU or
external assets are needed.

On Ubuntu, install the build tools and Python 3 for the CLI tests if needed.

```sh
sudo apt install build-essential python3
```

From the project root, run

```sh
make
./build/slate
./build/slate frame.png
make test
```

The first run writes `cube.png` and prints `saved cube.png`. The optional
argument selects a different file. The parent directory must exist.
An existing output file is overwritten. A render or output error returns
1 and extra arguments return 2. Errors go to stderr.

## How the frame is drawn

- `src/main.cpp` sets the dimensions, background, model rotation and camera.
  Edit these values and rebuild to change the view.
- `render_pipeline(fb, model, view, projection)` transforms the eight vertices
  in `src/mesh.h` and clips the twelve triangles against all six frustum
  planes before dividing by w.
- The viewport flips y so the first image row is at the top. The renderer
  culls backfaces and degenerate triangles, then tests pixel centers using
  the top-left rule. Two triangles sharing an edge cover it once.
- The depth buffer stores interpolated depth in [0, 1]. A smaller value
  wins. Clearing to 1 discards samples exactly on the far plane.
  Call `fb.clear(r, g, b)` once per frame. Multiple pipeline calls can
  share the same depth buffer before `fb.savePNG(filename)`.

Use a positive aspect ratio, a vertical field of view in radians between
0 and π, and positive near and far distances with near < far. Keep the
camera up vector independent of its viewing direction. The renderer uses
float transforms and one sample per pixel. Fine silhouettes can move by
one sample with rounding. The mesh and face colors are fixed in the source.

## Verification

`make test` runs six C++ checks and four Python standard library tests.
They cover transforms, buffer bounds, shared edges, culling, draw order,
clipping, ray intersections, PNG structure, repeat output and CLI failures.
The full-device check skips on systems without `/dev/full`.

On Linux with GCC 12.3 and the default flags, the demo covered 78,173
pixels. An independent scanline fill using the projected vertices agreed
on all 480,000 pixels. A double-precision ray–box check differed at one
silhouette pixel. These are measurements of this view.

To time a complete process including PNG compression and file output, run

```sh
python3 -m timeit -n 10 -r 5 -s 'import subprocess' \
    'subprocess.run(["./build/slate", "frame.png"], check=True, stdout=subprocess.DEVNULL)'
```

On a Ryzen 5 5600H with GCC 12.3 at `-O2`, the best of five ten-run
averages was 31.5 ms per invocation. Disk and system load affect this time.
