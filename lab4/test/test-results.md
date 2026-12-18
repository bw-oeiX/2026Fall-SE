# 测试执行记录

## 基线

实验三复制版执行 `build.ps1 -RunTests`：构建完成，原有自动测试 PASS。

将新增回归测试放在未修复的 `util.cpp`、`event.cpp` 上运行：失败信息为“应该拒绝但未拒绝: 非法时间应被拒绝: 2023-02-29T10:00”，原始输出见 `analyze/baseline-regression.txt`。

## 修复后

执行 `build.ps1 -RunTests`：退出码 0；输出 `PASS: account, states, payment, waitlist, timeout, refund, report, check-in, statistics, concurrency`。

单元测试重点：北京时间解析共 13 个输入（5 个有效、8 个无效），另有 CSV 字段转义 4 个输入、查询非法排序及超大页码 2 个输入。总计 19 个新增断言场景。

集成测试使用原有 `core_flow`：账号、活动、报名订单、治理统计、数据库、时间工具 6 个模块协作；覆盖管理员改密、类别、发布审核、组合查询、报名、候补、支付、退款、签到及统计。

模糊测试：`fuzz_time.py` 使用固定随机种子 20261218 生成 1000 个输入，针对 C++ 时间解析目标运行，退出码 0，无崩溃或超时。隔离的 `seeded_crash.cpp` 用 `NULL` 输入复现故意植入的 `abort`，Windows 返回码 3221226505；此文件不参与交付程序编译。示例输入见 `crash_input.txt`。
