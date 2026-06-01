# 3DFace Work

A pair of Qt/C++ desktop applications for detecting facial landmarks in 2D images, constructing 3D face meshes, and interactively viewing and editing 3D face scan data.

## Projects

### 3DFaceRendering

Generates a 3D extruded face model from a 2D grayscale face image.

**Pipeline:**
1. Load a face image (PGM/JPEG/PNG)
2. Run STASM Active Shape Model to detect up to 76 facial landmarks
3. Augment landmarks with synthetic points (top-of-head, nose bridge, eyebrow midpoints)
4. Load a pre-computed face triangulation (`stasmFaceTriangulationSmooth0.txt`)
5. Optionally subdivide triangles for smoother meshes (Sierpinski-style midpoint subdivision)
6. Load per-vertex depth deviations (`Deviations/GenDevs<N>.txt`) and extrude the mesh in 3D
7. Render the textured, extruded face in OpenGL with interactive rotation/zoom

**Controls:** extrusion amount, face buffer padding, smoothing passes, background/mesh/buffer display toggles, nose detection threshold.

**Image processing extras:** Scharr gradient analysis, Laplacian filtering, histogram equalization, and a nose-centerline tracker are computed alongside the 3D render.

### 3DFaceViewer

Interactively views and edits pre-scanned 3D face point-cloud data.

**Features:**
- Load and browse a directory of 3D face scans
- OpenGL rendering with smooth shading, vertex normals, and optional mesh overlay
- Curvature analysis (X, Y, magnitude)
- Vertex selection and manual XYZ coordinate editing
- Alignment workflow: set reference landmarks (left eye, right eye, nose tip) and align scans
- Delaunay triangulation support
- Save/load face point positions
- Keyboard navigation (arrow keys to cycle landmark indices, Shift to hold selection)

## Dependencies

| Dependency | Notes |
|---|---|
| Qt 4.x | core, gui, opengl modules |
| OpenCV | core, imgproc, highgui, ml, features2d, calib3d, objdetect, legacy, flann |
| STASM 3.1 | Active Shape Model library; expected at `/home/<home_dir>/stasm3.1/` |
| OpenGL / GLU / GLEW | For 3DFaceRendering |
| OpenGL / GLU | For 3DFaceViewer |
| GSL + GSLcblas | GNU Scientific Library (used by STASM) |
| libjpeg | JPEG image I/O |
| libpng | PNG image I/O |

## Build

Each sub-project is built independently with qmake.

```bash
# 3DFaceRendering
cd 3DFaceRendering
qmake 3DFaceRendering.pro
make

# 3DFaceViewer
cd 3DFaceViewer
qmake 3DFaceView.pro
make
```

> **Note:** The `.pro` files hard-code the STASM path (`/home/<home_dir>/stasm3.1/`) and several data paths. Update `STASMLOC` in `3DFaceRendering.pro` and the path constants in `mainwindow.cpp` for both projects before building on a different machine.

## Data Files

`3DFaceRendering` expects a `DataForProjects/` directory containing:

```
DataForProjects/
  stasmFaceTriangulationSmooth0.txt   # Triangle index triplets (comma-separated)
  Deviations/
    GenDevs0.txt                      # Per-vertex depth deviations for 0 smoothing passes
    GenDevs1.txt                      # Per-vertex depth deviations for 1 smoothing pass
    ...
```

`3DFaceViewer` expects 3D face scan directories under `DataForProjects/3D Faces/AllFaces/`.

## Project Structure

```
3DFace Work/
├── 3DFaceRendering/
│   ├── 3DFaceRendering.pro     # qmake project
│   ├── main.cpp
│   ├── mainwindow.{h,cpp,ui}   # Main window: STASM pipeline, mesh construction
│   ├── gldisplaypanel.{h,cpp}  # OpenGL widget: textured 3D face rendering
│   ├── imageWidget.{h,cpp}     # 2D image display widget
│   ├── MatToQImage.{h,cpp}     # OpenCV Mat → QImage conversion
│   ├── glm.{h,cpp}             # OBJ model loader (GLM)
│   └── image.{h,cpp}           # Image utilities
└── 3DFaceViewer/
    ├── 3DFaceView.pro          # qmake project
    ├── main.cpp
    ├── mainwindow.{h,cpp,ui}   # Main window: scan browser, alignment UI
    ├── gldisplaypanel.{h,cpp}  # OpenGL widget: 3D scan viewer/editor
    ├── face.{h,cpp}            # Face data model
    ├── facepoint.{h,cpp}       # Individual face point
    ├── mesh.{h,cpp}            # Mesh data model
    ├── meshpoint.{h,cpp}       # Mesh point
    ├── meshtri.{h,cpp}         # Mesh triangle
    └── delaunaygroup.{h,cpp}   # Delaunay triangulation helpers
```