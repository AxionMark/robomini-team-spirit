# Team Spirit · 仿真相机录像与裁判结果核验

本目录对应算法中期考核的相机显示、图像留档、阶段计分与离线验收。随附的比赛录像来自先前的一次 Gazebo 运行。

## 离线核验

使用 Python 3.11 或更高版本。从本目录运行以下命令。将参数替换为材料包内原始证据目录的实际位置。

```text
python robomini_score_check.py "../04_原始运行证据"
```

脚本读取 official-results.json，对照 first-20-referee.log 的有效命中条目、累计得分和原始录像的 SHA-256。退出码 0 表示已提供的检查均通过，1 表示数据不一致，2 表示读取失败。离线核验只使用 Python 标准库。

## 仿真画面预览与记录

仿真系统需已运行并发布 /vision/annotated、/rune/state、/rune/hit、/score。环境使用 ROS 2 Jazzy、rclpy、sensor_msgs、赛事提供的 robomini_interfaces、NumPy 和 OpenCV。预览需要图形会话。在已加载 ROS 和赛事消息工作区的终端中，从本目录运行以下命令。

```text
python3 -m recorder --ros-args -p display:=true -p use_sim_time:=true -p output_dir:=./review-run
```

recorder/record.py 保留队伍中期考核版本的录像代码。node.py 仅保留原文件中的图像转换与时间读取函数，overlay.py 仅保留原文件中的文字绘制函数。__main__.py 提供独立启动入口。录像器订阅已经标注的相机图像并显示裁判数据。结果首次达到四个 5/5 且经过短暂留档后结束。手动退出可使用 Ctrl+C。

## 证据范围

本目录是展示与复核工具的源码快照。第 1 题的识别和第 3 题的位姿及转角有运行画面佐证，完整比赛算法与仿真场景不在此目录。历史运行的结果 JSON 由原始裁判与仿真日志重建。逐题展示文件使用同一次运行的录像和截图。
