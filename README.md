# pymvs-texture
# pytexrecon

Python bindings for [mvs-texturing](https://github.com/nmoehrle/mvs-texturing), a library for multi-view stereo texturing. This project follows the same design pattern as [pycolmap](https://github.com/colmap/pycolmap).

## Overview

`pytexrecon` provides a Python interface to the mvs-texturing library, allowing you to generate textured 3D meshes from multi-view images and camera parameters.

## Installation

### From GitHub (source)

```bash
# Install directly from GitHub (requires cmake and C++ compiler)
pip install git+https://github.com/your-username/pytexrecon.git#egg=pytexrecon
