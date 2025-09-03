"""
pytexrecon: Python bindings for mvs-texturing
=============================================
A Python interface for multi-view stereo texturing, wrapping the mvs-texturing library.
"""

from .pytexrecon_core import (
    run_texturing,
    __version__
)
from pathlib import Path
from typing import Optional


def texturing(
    mesh_path: str,
    images_dir: str,
    intrinsics_path: str,
    poses_dir: str,
    output_prefix: str,
    resolution: int = 256,
    fill_holes: bool = True,
    num_threads: int = 0
) -> None:
    """
    High-level wrapper for multi-view stereo texturing.

    Args:
        mesh_path: Path to input mesh file (must be .ply format)
        images_dir: Path to directory containing input images
        intrinsics_path: Path to camera intrinsics file
        poses_dir: Path to directory containing camera pose files
        output_prefix: Prefix for output files (will generate .obj and texture images)
        resolution: Resolution of the generated texture maps (default: 256)
        fill_holes: Whether to fill holes in the texture (default: True)
        num_threads: Number of threads to use (0 = auto-detect, default: 0)

    Raises:
        FileNotFoundError: If any input path does not exist
        RuntimeError: If texturing fails for any reason
    """
    # Validate input paths
    mesh_path = Path(mesh_path).resolve()
    images_dir = Path(images_dir).resolve()
    intrinsics_path = Path(intrinsics_path).resolve()
    poses_dir = Path(poses_dir).resolve()
    output_prefix = Path(output_prefix).resolve()

    if not mesh_path.exists():
        raise FileNotFoundError(f"Mesh file not found: {mesh_path}")
    if not images_dir.is_dir():
        raise NotADirectoryError(f"Images directory not found: {images_dir}")
    if not intrinsics_path.exists():
        raise FileNotFoundError(f"Intrinsics file not found: {intrinsics_path}")
    if not poses_dir.is_dir():
        raise NotADirectoryError(f"Poses directory not found: {poses_dir}")

    # Create output directory if needed
    if not output_prefix.parent.exists():
        output_prefix.parent.mkdir(parents=True, exist_ok=True)

    # Call C++ binding
    run_texturing(
        mesh_path=str(mesh_path),
        images_dir=str(images_dir),
        intrinsics_path=str(intrinsics_path),
        poses_dir=str(poses_dir),
        output_prefix=str(output_prefix),
        resolution=resolution,
        fill_holes=fill_holes,
        num_threads=num_threads
    )


# Expose public API
__all__ = [
    "texturing",
    "__version__"
]
