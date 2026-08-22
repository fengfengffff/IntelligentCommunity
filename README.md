# 🏠 智慧社区物业管理系统

基于 **Qt 6.10.3** 和 **C++** 开发的桌面端物业管理系统，支持管理员、工作人员、业主三端登录，覆盖小区物业管理的核心业务流程。

![Qt](https://img.shields.io/badge/Qt-6.10.3-brightgreen.svg) ![C++](https://img.shields.io/badge/C++-11-blue.svg) ![SQLite](https://img.shields.io/badge/SQLite-3-003B57.svg) ![License](https://img.shields.io/badge/License-MIT-yellow.svg)

---

## 功能特性

**登录认证**
- 管理员 / 工作人员 / 业主 三角色登录
- 记住密码功能
- 密码输入掩码保护

**业主管理**
- 业主信息的增删改查
- 业主信息登记（姓名/密码/电话/地址）
- 业主与房屋关联

**房屋管理**
- 房屋信息登记
- 房屋面积、户型、地址管理

**车位管理**
- 车位信息录入
- 车位申请与分配
- 车位状态查看（空闲/占用）

**缴费管理**
- 物业费 / 车位费在线缴纳
- 缴费记录查询
- 欠费统计
- 价格标准维护

**报修管理**
- 业主提交故障报修
- 工单状态流转（待处理 → 处理中 → 已完成）
- 维修评价（星级 + 文字评价）

**考勤管理**
- 员工请假申请
- 请假审批
- 月度出勤统计

**系统管理**
- 系统初始化（清空数据）
- 价格标准设置
- 工作人员账号管理

---

## 技术栈

| 技术 | 说明 |
|------|------|
| Qt 6.10.3 | GUI 框架 |
| C++11 | 编程语言 |
| SQLite 3 | 嵌入式数据库 |
| Qt Widgets | 界面控件 |
| QSqlTableModel | 数据绑定 |
| QSettings | 配置管理 |
| Git | 版本控制 |

---

## 项目结构

```
IntelligentCommunity/
├── logindialog.cpp/h/ui      # 登录认证模块
├── managermanage.cpp/h/ui    # 管理员主界面
├── workermanage.cpp/h/ui     # 工作人员主界面
├── ownermanage.cpp/h/ui      # 业主主界面
├── ownerinfo.cpp/h/ui        # 业主信息登记
├── workerinfo.cpp/h/ui       # 工作人员添加
├── houseinfo.cpp/h/ui        # 房屋信息登记
├── carstationinfo.cpp/h/ui   # 车位信息录入
├── applycarstation.cpp/h/ui  # 车位申请
├── paymanage.cpp/h/ui        # 缴费管理
├── ownerpayself.cpp/h/ui     # 自助缴费
├── pricemanage.cpp/h/ui      # 价格维护
├── issueinfo.cpp/h/ui        # 故障报修
├── issueassessment.cpp/h/ui  # 维修评价
├── workerfree.cpp/h/ui       # 考勤管理
├── initsystem.cpp/h/ui       # 系统初始化
├── setowner.cpp/h/ui         # 设置业主
├── main.cpp                  # 程序入口
├── image/                    # 图片资源
└── IntelligentCommunity.pro  # Qt 项目文件
```

---

## 快速开始

**环境要求**

| 工具 | 版本 |
|------|------|
| Qt | 6.10.3 或更高 |
| 编译器 | MinGW 64-bit / MSVC 2019 |
| 操作系统 | Windows 10+ / Linux / macOS |

**运行步骤**

```bash
git clone https://github.com/fengfengfff/IntelligentCommunity.git
```

用 Qt Creator 打开 `IntelligentCommunity.pro`，选择编译套件，点击运行即可。

**默认账号**

| 角色 | 用户名 | 密码 |
|------|--------|------|
| 管理员 | admin | 123456 |
| 工作人员 | worker1 | 123456 |
| 业主 | 张三 | 123456 |

---

## 数据库结构

项目使用 SQLite 数据库（`IntelligentCommunity.db`），包含以下核心表：

| 表名 | 说明 |
|------|------|
| worker | 工作人员账号 |
| houseowner | 业主信息 |
| house | 房屋信息 |
| carstation | 车位信息 |
| priceRecord | 缴费记录 |
| price | 价格标准 |
| errorinfo | 报修信息 |
| workerattend | 考勤记录 |

---

## 项目亮点

- 完整的三端分离：管理员 / 工作人员 / 业主各自独立界面
- MVC 架构：QSqlTableModel + QTableView 数据绑定
- 参数绑定防 SQL 注入：prepare() + bindValue()
- 事务支持保证数据一致性
- QSettings 跨平台配置保存
- 注释覆盖率 80%+
- 使用 QRegularExpression 替代 Qt 6 废弃的 QRegExp

---

## Qt 6 升级说明

本项目已从 Qt 4 迁移至 Qt 6.10.3，主要升级工作包括：

- 信号槽语法从宏升级为函数指针
- QRegExp 替换为 QRegularExpression
- 使用 Qt 6 推荐的正则验证器 QRegularExpressionValidator

---

## 常见问题

**编译报错 "QRegExp not found"？**
这是 Qt 6 兼容性问题，项目中已将 `QRegExp` 替换为 `QRegularExpression`。

**数据库连接失败？**
确保 `IntelligentCommunity.db` 文件在程序运行目录下。

**登录提示"账号不存在"？**
检查数据库是否包含测试数据，或使用默认账号 `admin / 123456`。

---

## 开发路线

- [x] 登录认证模块
- [x] 业主管理模块
- [x] 缴费管理模块
- [x] 报修管理模块
- [x] 车位管理模块
- [x] 考勤管理模块
- [x] 系统初始化模块
- [ ] 数据导出（Excel）
- [ ] 数据可视化（图表）
- [ ] 网络远程访问

---

## 许可证

本项目采用 MIT 许可证，可自由使用、修改和分发。

## 作者

**丰锋** (fengfengfff)

GitHub: [fengfengfff](https://github.com/fengfengfff)

---

如果这个项目对你有帮助，欢迎点个 Star ⭐

有问题或建议，欢迎提 Issue 或 Pull Request。
