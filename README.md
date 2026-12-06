# 📚 Library Management System (图书管理系统)

这是一个基于 C++ 编写的命令行图书管理系统。项目采用面向对象的设计思想，实现了图书的增删改查以及借阅、归还等核心业务逻辑，并通过本地文件实现数据的持久化存储。

## ✨ 功能特性

- **图书添加**：支持录入新图书的书名与作者信息。
- **图书删除**：通过关键词检索图书，并支持按列表编号进行精准删除。
- **图书查找**：支持按关键词（书名或作者）模糊检索。
- **全量展示**：以对齐的表格形式展示所有图书的编号、书名、作者、借出状态及添加时间。
- **借阅与归还**：支持对未借出/已借出的图书进行借阅或归还操作。
- **数据持久化**：程序启动时自动读取 `books.dat`，退出时自动保存，确保数据不丢失。
- **防呆设计**：输入编号时包含非法字符校验、越界校验，并支持输入 `CANCEL` 或 `0` 取消当前操作。

## 🛠️ 技术栈

- **开发语言**：C++ (C++11 及以上)
- **核心库**：STL (`vector`, `iostream`, `fstream`, `iomanip`, `chrono` 等)
- **开发工具**：Visual Studio (2019 / 2022)
- **运行平台**：Windows (使用了 `localtime_s` 安全函数)

## 🚀 快速开始

### 编译与运行

1. 克隆本仓库：
   ```bash
   git clone https://github.com/PanSiheng/LibraryManageSystem.git
2. 编译：
   vs 下直接构建。
   
   其他环境输入
   ```bash
   g++ LibraryManageSystem.cpp Book.h Library.h Library.cpp -o LibraryManageSystem
   ```
   即可。