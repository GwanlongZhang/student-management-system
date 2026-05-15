#include <iostream>
#include <string>
#include <vector>
#include <sqlite3.h>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <ctime>

using namespace std;

class Database {
private:
    sqlite3* db;

public:
    Database(const string& dbName) {
        if (sqlite3_open(dbName.c_str(), &db) != SQLITE_OK) {
            cerr << "无法打开数据库: " << sqlite3_errmsg(db) << endl;
            exit(1);
        }
        initTables();
    }

    ~Database() {
        sqlite3_close(db);
    }

    void initTables() {
        const char* sql =
            "CREATE TABLE IF NOT EXISTS students ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "student_id TEXT UNIQUE NOT NULL,"
            "name TEXT NOT NULL,"
            "major TEXT NOT NULL,"
            "grade INTEGER NOT NULL);"

            "CREATE TABLE IF NOT EXISTS scores ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "student_id TEXT NOT NULL,"
            "course TEXT NOT NULL,"
            "score REAL NOT NULL,"
            "semester TEXT NOT NULL,"
            "FOREIGN KEY(student_id) REFERENCES students(student_id));"

            "CREATE TABLE IF NOT EXISTS logs ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "action TEXT NOT NULL,"
            "details TEXT,"
            "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP);";

        char* errMsg;
        if (sqlite3_exec(db, sql, nullptr, nullptr, &errMsg) != SQLITE_OK) {
            cerr << "创建表失败: " << errMsg << endl;
            sqlite3_free(errMsg);
        }
    }

    void logAction(const string& action, const string& details = "") {
        string sql = "INSERT INTO logs (action, details) VALUES (?, ?)";
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, action.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, details.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }

    bool addStudent(const string& studentId, const string& name,
                    const string& major, int grade) {
        string sql = "INSERT INTO students (student_id, name, major, grade) VALUES (?, ?, ?, ?)";
        sqlite3_stmt* stmt;

        if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
            return false;
        }

        sqlite3_bind_text(stmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, name.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, major.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 4, grade);

        bool success = sqlite3_step(stmt) == SQLITE_DONE;
        sqlite3_finalize(stmt);

        if (success) {
            logAction("ADD_STUDENT", "Added: " + name + " (" + studentId + ")");
        }
        return success;
    }

    void listStudents() {
        string sql = "SELECT student_id, name, major, grade FROM students ORDER BY grade DESC";
        sqlite3_stmt* stmt;

        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

        cout << "\n" << string(80, '=') << endl;
        cout << left << setw(12) << "学号"
             << setw(15) << "姓名"
             << setw(30) << "专业"
             << setw(10) << "年级" << endl;
        cout << string(80, '-') << endl;

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            cout << left << setw(12) << (const char*)sqlite3_column_text(stmt, 0)
                 << setw(15) << (const char*)sqlite3_column_text(stmt, 1)
                 << setw(30) << (const char*)sqlite3_column_text(stmt, 2)
                 << setw(10) << sqlite3_column_int(stmt, 3) << endl;
        }
        cout << string(80, '=') << endl;

        sqlite3_finalize(stmt);
    }

    bool deleteStudent(const string& studentId) {
        string sql = "DELETE FROM students WHERE student_id = ?";
        sqlite3_stmt* stmt;

        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);

        bool success = sqlite3_step(stmt) == SQLITE_DONE;
        sqlite3_finalize(stmt);

        if (success) {
            sql = "DELETE FROM scores WHERE student_id = ?";
            sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
            sqlite3_bind_text(stmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);

            logAction("DELETE_STUDENT", "Deleted: " + studentId);
        }
        return success;
    }

    bool addScore(const string& studentId, const string& course,
                  double score, const string& semester) {
        string sql = "INSERT INTO scores (student_id, course, score, semester) VALUES (?, ?, ?, ?)";
        sqlite3_stmt* stmt;

        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, course.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 3, score);
        sqlite3_bind_text(stmt, 4, semester.c_str(), -1, SQLITE_TRANSIENT);

        bool success = sqlite3_step(stmt) == SQLITE_DONE;
        sqlite3_finalize(stmt);

        if (success) {
            logAction("ADD_SCORE", studentId + ": " + course + " - " + to_string(score));
        }
        return success;
    }

    void viewScores(const string& studentId) {
        string sql = "SELECT s.name, s.major, sc.course, sc.score, sc.semester "
                    "FROM students s LEFT JOIN scores sc ON s.student_id = sc.student_id "
                    "WHERE s.student_id = ?";
        sqlite3_stmt* stmt;

        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
        sqlite3_bind_text(stmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);

        bool first = true;
        cout << "\n" << string(80, '=') << endl;

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            if (first) {
                cout << "学生: " << (const char*)sqlite3_column_text(stmt, 0) << endl;
                cout << "专业: " << (const char*)sqlite3_column_text(stmt, 1) << endl;
                cout << string(80, '-') << endl;
                cout << left << setw(25) << "课程"
                     << setw(10) << "成绩"
                     << setw(15) << "学期" << endl;
                cout << string(80, '-') << endl;
                first = false;
            }

            if (sqlite3_column_type(stmt, 2) != SQLITE_NULL) {
                cout << left << setw(25) << (const char*)sqlite3_column_text(stmt, 2)
                     << setw(10) << fixed << setprecision(1) << sqlite3_column_double(stmt, 3)
                     << setw(15) << (const char*)sqlite3_column_text(stmt, 4) << endl;
            }
        }

        if (first) {
            cout << "未找到该学生" << endl;
        }
        cout << string(80, '=') << endl;

        sqlite3_finalize(stmt);
    }

    void exportToCSV(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "无法创建文件" << endl;
            return;
        }

        file << "学号,姓名,专业,年级\n";

        string sql = "SELECT student_id, name, major, grade FROM students";
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            file << (const char*)sqlite3_column_text(stmt, 0) << ","
                 << (const char*)sqlite3_column_text(stmt, 1) << ","
                 << (const char*)sqlite3_column_text(stmt, 2) << ","
                 << sqlite3_column_int(stmt, 3) << "\n";
        }

        sqlite3_finalize(stmt);
        file.close();

        logAction("EXPORT_DATA", "Exported to " + filename);
        cout << "数据已导出到 " << filename << endl;
    }

    void viewLogs(int limit = 20) {
        string sql = "SELECT action, details, timestamp FROM logs ORDER BY id DESC LIMIT ?";
        sqlite3_stmt* stmt;

        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
        sqlite3_bind_int(stmt, 1, limit);

        cout << "\n" << string(80, '=') << endl;
        cout << "操作日志 (最近" << limit << "条)" << endl;
        cout << string(80, '-') << endl;

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            cout << "[" << (const char*)sqlite3_column_text(stmt, 2) << "] "
                 << (const char*)sqlite3_column_text(stmt, 0);
            if (sqlite3_column_type(stmt, 1) != SQLITE_NULL) {
                cout << " - " << (const char*)sqlite3_column_text(stmt, 1);
            }
            cout << endl;
        }
        cout << string(80, '=') << endl;

        sqlite3_finalize(stmt);
    }
};

void showMenu() {
    cout << "\n========== 学生管理系统 ==========" << endl;
    cout << "1. 添加学生" << endl;
    cout << "2. 查看所有学生" << endl;
    cout << "3. 删除学生" << endl;
    cout << "4. 添加成绩" << endl;
    cout << "5. 查看学生成绩" << endl;
    cout << "6. 导出数据" << endl;
    cout << "7. 查看操作日志" << endl;
    cout << "0. 退出" << endl;
    cout << "=================================" << endl;
    cout << "请选择: ";
}

int main() {
    Database db("students.db");

    int choice;
    string studentId, name, major, course, semester, filename;
    int grade;
    double score;

    while (true) {
        showMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "学号: "; getline(cin, studentId);
                cout << "姓名: "; getline(cin, name);
                cout << "专业: "; getline(cin, major);
                cout << "年级: "; cin >> grade; cin.ignore();

                if (db.addStudent(studentId, name, major, grade)) {
                    cout << "添加成功！" << endl;
                } else {
                    cout << "添加失败（学号可能已存在）" << endl;
                }
                break;

            case 2:
                db.listStudents();
                break;

            case 3:
                cout << "请输入要删除的学号: "; getline(cin, studentId);
                if (db.deleteStudent(studentId)) {
                    cout << "删除成功！" << endl;
                } else {
                    cout << "删除失败" << endl;
                }
                break;

            case 4:
                cout << "学号: "; getline(cin, studentId);
                cout << "课程: "; getline(cin, course);
                cout << "成绩: "; cin >> score; cin.ignore();
                cout << "学期 (如2024-1): "; getline(cin, semester);

                if (db.addScore(studentId, course, score, semester)) {
                    cout << "成绩添加成功！" << endl;
                } else {
                    cout << "添加失败" << endl;
                }
                break;

            case 5:
                cout << "请输入学号: "; getline(cin, studentId);
                db.viewScores(studentId);
                break;

            case 6:
                cout << "文件名 (如students.csv): "; getline(cin, filename);
                db.exportToCSV(filename);
                break;

            case 7:
                db.viewLogs();
                break;

            case 0:
                cout << "再见！" << endl;
                return 0;

            default:
                cout << "无效选择" << endl;
        }
    }

    return 0;
}
