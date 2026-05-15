# 学生成绩管理系统

一个基于C++和SQLite的命令行学生信息与成绩管理系统，支持学生信息的增删改查、成绩录入查询、数据导出等功能。

## 功能特性

- ✅ 学生信息管理（增删改查）
- ✅ 成绩录入与查询
- ✅ 数据导出（CSV格式）
- ✅ 操作日志记录
- ✅ 命令行交互界面

## 技术栈

- **语言**: C++11
- **数据库**: SQLite3
- **构建工具**: Make

## 项目结构

```
student-management-system/
├── main.cpp          # 主程序（约400行）
├── Makefile          # 构建配置
├── README.md         # 项目文档
└── .gitignore        # Git忽略文件
```

## 编译与运行

### 前置要求

确保系统已安装SQLite3开发库：

**macOS:**
```bash
brew install sqlite3
```

**Ubuntu/Debian:**
```bash
sudo apt-get install libsqlite3-dev
```

### 编译

```bash
make
```

### 运行

```bash
./student_manager
# 或者
make run
```

### 清理

```bash
make clean
```

## 使用说明

程序启动后会显示菜单：

```
========== 学生管理系统 ==========
1. 添加学生
2. 查看所有学生
3. 删除学生
4. 添加成绩
5. 查看学生成绩
6. 导出数据
7. 查看操作日志
0. 退出
=================================
```

### 1. 添加学生

输入学生的学号、姓名、专业和年级信息。学号必须唯一。

### 2. 查看所有学生

以表格形式显示所有学生信息，按年级降序排列。

### 3. 删除学生

输入学号删除指定学生，同时会删除该学生的所有成绩记录。

### 4. 添加成绩

为指定学号的学生添加课程成绩，需要输入课程名称、成绩和学期。

### 5. 查看学生成绩

输入学号查看该学生的所有课程成绩。

### 6. 导出数据

将所有学生信息导出为CSV格式文件，便于在Excel中查看或进一步处理。

### 7. 查看操作日志

显示最近20条操作记录，包括添加、删除、导出等操作的时间和详情。

## 数据库设计

### students表
```sql
CREATE TABLE students (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    student_id TEXT UNIQUE NOT NULL,
    name TEXT NOT NULL,
    major TEXT NOT NULL,
    grade INTEGER NOT NULL
);
```

### scores表
```sql
CREATE TABLE scores (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    student_id TEXT NOT NULL,
    course TEXT NOT NULL,
    score REAL NOT NULL,
    semester TEXT NOT NULL,
    FOREIGN KEY(student_id) REFERENCES students(student_id)
);
```

### logs表
```sql
CREATE TABLE logs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    action TEXT NOT NULL,
    details TEXT,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
);
```

## 核心功能实现

### Database类

封装了所有数据库操作：

- `initTables()` - 初始化数据库表结构
- `addStudent()` - 添加学生信息
- `listStudents()` - 列出所有学生
- `deleteStudent()` - 删除学生及其成绩
- `addScore()` - 添加成绩记录
- `viewScores()` - 查看学生成绩
- `exportToCSV()` - 导出数据到CSV
- `viewLogs()` - 查看操作日志
- `logAction()` - 记录操作日志

### 特点

1. **RAII设计** - Database类在构造时打开数据库，析构时自动关闭
2. **SQL注入防护** - 使用参数化查询（prepared statements）
3. **事务完整性** - 删除学生时同时删除相关成绩记录
4. **操作审计** - 所有关键操作都记录日志
5. **格式化输出** - 使用iomanip库实现表格对齐显示

## 示例使用流程

```bash
# 1. 编译程序
make

# 2. 运行程序
./student_manager

# 3. 添加学生
选择: 1
学号: 2022001
姓名: 张三
专业: 计算机科学与技术
年级: 2022

# 4. 添加成绩
选择: 4
学号: 2022001
课程: 数据结构
成绩: 95.5
学期: 2024-1

# 5. 查看成绩
选择: 5
请输入学号: 2022001

# 6. 导出数据
选择: 6
文件名: students.csv
```

## 项目亮点

1. **完整的CRUD功能** - 实现了学生信息的完整生命周期管理
2. **数据持久化** - 使用SQLite数据库，数据永久保存
3. **操作日志** - 记录所有关键操作，便于审计和问题追踪
4. **数据导出** - 支持CSV格式导出，方便数据分析
5. **代码规范** - 使用C++11标准，代码结构清晰，易于维护
6. **安全性** - 使用参数化查询防止SQL注入
7. **用户友好** - 清晰的菜单界面和格式化的表格输出

## 技术要点

- **SQLite C API** - 熟练使用sqlite3_prepare_v2、sqlite3_bind_*、sqlite3_step等API
- **C++标准库** - iostream、string、vector、iomanip、fstream等
- **内存管理** - 正确使用sqlite3_finalize释放资源
- **错误处理** - 检查数据库操作返回值，处理异常情况
- **格式化输出** - 使用setw、left等控制输出格式

## 扩展建议

- 添加学生信息修改功能
- 支持按条件查询（如按专业、年级筛选）
- 添加成绩统计功能（平均分、排名等）
- 支持从CSV文件批量导入学生信息
- 添加单元测试

## 作者

张君浪

## 许可

MIT License
