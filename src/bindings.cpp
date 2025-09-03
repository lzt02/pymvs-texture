#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/filesystem.h>
#include <stdexcept>

// 引入 mvs-texturing 核心头文件
#include "texturing/arguments.h"
#include "texturing/texturing.h"
#include "util/exception.h"

namespace py = pybind11;
namespace fs = std::filesystem;

/**
 * @brief 纹理重建核心函数（封装 mvs-texturing 的 texturing() 接口）
 * 
 * @param mesh_path 输入网格文件路径（.ply 格式）
 * @param images_dir 图像目录路径
 * @param intrinsics_path 相机内参文件路径
 * @param poses_dir 相机外参目录路径
 * @param output_prefix 输出文件前缀
 * @param resolution 纹理图分辨率（默认 256）
 * @param fill_holes 是否填充纹理孔洞（默认 true）
 * @param num_threads 线程数（默认 0 表示自动检测）
 */
void run_texturing(
    const fs::path& mesh_path,
    const fs::path& images_dir,
    const fs::path& intrinsics_path,
    const fs::path& poses_dir,
    const fs::path& output_prefix,
    int resolution = 256,
    bool fill_holes = true,
    int num_threads = 0
) {
    // 验证输入路径
    if (!fs::exists(mesh_path)) {
        throw std::invalid_argument("Mesh file not found: " + mesh_path.string());
    }
    if (!fs::is_directory(images_dir)) {
        throw std::invalid_argument("Images directory not found: " + images_dir.string());
    }
    if (!fs::exists(intrinsics_path)) {
        throw std::invalid_argument("Intrinsics file not found: " + intrinsics_path.string());
    }
    if (!fs::is_directory(poses_dir)) {
        throw std::invalid_argument("Poses directory not found: " + poses_dir.string());
    }

    // 创建输出目录
    if (!fs::exists(output_prefix.parent_path())) {
        fs::create_directories(output_prefix.parent_path());
    }

    // 配置 mvs-texturing 参数
    mvs::Arguments args;
    args.mesh = mesh_path;
    args.images = images_dir;
    args.intrinsics = intrinsics_path;
    args.poses = poses_dir;
    args.output = output_prefix;
    args.resolution = resolution;
    args.fillHoles = fill_holes;
    args.numThreads = num_threads;

    // 执行纹理重建（捕获 mvs-texturing 的异常并转换为 Python 异常）
    try {
        mvs::texturing(args);
    } catch (const mvs::Exception& e) {
        throw std::runtime_error("mvs-texturing error: " + std::string(e.what()));
    } catch (const std::exception& e) {
        throw std::runtime_error("Error during texturing: " + std::string(e.what()));
    }
}

// 绑定 Python 模块
PYBIND11_MODULE(pytexrecon_core, m) {
    m.doc() = R"pbdoc(
        pytexrecon: Python bindings for mvs-texturing
        -------------------------------------------
        Provides access to multi-view stereo texturing functionality.
    )pbdoc";

    // 暴露版本信息
    m.attr("__version__") = VERSION_INFO;

    // 暴露核心函数
    m.def("run_texturing", &run_texturing,
        py::arg("mesh_path"),
        py::arg("images_dir"),
        py::arg("intrinsics_path"),
        py::arg("poses_dir"),
        py::arg("output_prefix"),
        py::arg("resolution") = 256,
        py::arg("fill_holes") = true,
        py::arg("num_threads") = 0,
        R"pbdoc(
            Run multi-view stereo texturing.

            Args:
                mesh_path: Path to input mesh (.ply)
                images_dir: Directory containing input images
                intrinsics_path: Path to camera intrinsics file
                poses_dir: Directory containing camera poses
                output_prefix: Prefix for output files
                resolution: Texture resolution (default: 256)
                fill_holes: Whether to fill texture holes (default: True)
                num_threads: Number of threads (0 = auto, default: 0)
        )pbdoc"
    );
}
