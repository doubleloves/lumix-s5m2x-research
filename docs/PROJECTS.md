# 项目目录：实现与文档的分工

> 根目录保留 8 个工程文件夹，位置不变。文档看 [主题索引](topics/INDEX.md)，实际源码看这里。静态结果、模型回读、真实功能、画质、稳定性分别验收。

| 项目 | 角色与边界 |
|---|---|
| [谷歌相机算法](../谷歌相机算法/README.md) | HDR+／Night Sight／Super Res 与防抖算法的实现和实验结果；部分结果来自真机，机内异步硬件闭合仍须验证 |
| [防抖算法](../防抖算法/README.md) | 视频 ISP 与离线超级防抖；曲表共享平面有互斥，不将模型写回当自然实拍收益 |
| [OpenHarmony](../OpenHarmony/README.md) | 原厂 Linux 4.19、定制 6.6 轻量服务和标准 OH 是不同路线；模型、真机只读与写入边界各自列出 |
| [af-research](../af-research/README.md) | 原生追焦、离线分析与回放；模块加载/回读不自动证明自然调用和真实镜头收益 |
| [ai-recognition](../ai-recognition/README.md) | 机内识别、模型与数据契约；合订本为派生阅读物，源码、数据与产品边界分开 |
| [arrilogc3](../arrilogc3/README.md) | 参数链标定、模拟和 ARRI LogC3 复现材料；参数对应不等于相机 RAW/成片像素一致 |
| [lumix-core](../lumix-core/README.md) | 菜单/插件/RAM包离线原型；demo、QEMU、真机部署互不替代 |
| [CamTop](../CamTop性能监测软件/README.md) | macOS 只读性能监视原型；实机回读、UI 与功能代理不得混称 |
| [FULL1080p 独立脚本](../1080p-full-60p-pdaf/01-成功路径与工具-20261221/sdm10a_full60p_20261221.py) | 保留单份独立脚本供追溯；删除了同包历史数据和重复报告，不承诺任何真机环境可直接执行 |

目录存在只说明开源/研究资产已归档，不印证每个程序已在本轮重新编译测试。原厂固件、逐机校准、密钥、采集数据和私有原始材料不在公共树发布。

[返回首页](../README.md) · [归档说明](ARCHIVE.md)
