## 来源和署名


[Clean Slate · Conspiracy 2021](https://conspiracy.hu/release/64k/clean_slate/)　[公开工程与 Phoenix 源码](https://github.com/ConspiracyHu/apEx-public/tree/fff9223ff22551fbab54b13f2e0eec8040e14c85)　[仓库许可](https://github.com/ConspiracyHu/apEx-public/blob/fff9223ff22551fbab54b13f2e0eec8040e14c85/LICENSE.txt)　[CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/)

原始美术、音乐与演示作品归 Conspiracy 及其作者。压缩包内 CleanSlate.txt 署名为 BoyC、Zoom 和 Gargaj。本移植读取用户所给 AMDfix 版本的视觉数据，参考公开的 `Projects/Clean Slate/cleanslate.apx` 和 Phoenix 源码，重算网格、纹理和变换，改写 GLSL 着色器并加入浏览器交互和导出功能。公开仓库标注 CC BY-NC 4.0。保留原作者署名与非商业使用说明。

原始 EXE 的 SHA-256 为 `e9e0d7f4618e82df29e8de7c62c20ab79db4668a4e040930ba9e633fd1104992`。工程包不含 EXE。


本移植修改了上述项目中的 Phoenix 源码。调整范围包括移除 Direct3D 资源创建与平台调用，加入标量数学兼容实现、项目专用资源绑定、WASM 导出及浏览器绘制接口。可修改的 C++、JavaScript 与 GLSL ES 源码随包提供。原作品和音乐的权利仍属于各自作者。


本版本还使用了随 AMDfix 作品提取的 step010.mvm 和公开项目所附 MVX 静态库中的音频处理逻辑。为在 WebAssembly 中运行，针对本曲转换了音频例程、设备调度与采样输出，并采用短采样块代替 Windows 运行时的音色库访问和曲谱采样解码。音色块包括本机 Windows gm.dls 的五个片段。这些片段及各自原始素材的权利归相应权利人。公开引擎仓库的许可不自动涵盖第三方素材。本项目用于非商业技术研究和演示。第三方素材不在本移植的授权范围内，未另行取得第三方素材再分发许可。
