#include "Logger.h"

Logger::Logger(string dbName) : dbName(dbName) {

	if (sqlite3_open(dbName.c_str(), &db) != SQLITE_OK) {
		cout << "Error opening database! " << endl;
	}
	else {
        string req = "CREATE TABLE IF NOT EXISTS Logs ("
            "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
			"MESSAGE TEXT NOT NULL, "
			"TIME DATETIME); "
            

			"CREATE TABLE IF NOT EXISTS Students ("
			"ID INTEGER PRIMARY KEY, "
			"NAME TEXT, "
			"LASTNAME TEXT, "
			"AGE INTEGER, "
			"AVG_GRADE REAL); "
            
            "CREATE TABLE IF NOT EXISTS Courses ("
            "ID INTEGER PRIMARY KEY, NAME TEXT); "
            
            "CREATE TABLE IF NOT EXISTS Student_Courses ("
			"STUDENT_ID INTEGER NOT NULL, "
			"NAME TEXT NOT NULL, "
			"LASTNAME TEXT NOT NULL, "
			"AGE INTEGER NOT NULL, "
			"COURSE_NAME TEXT NOT NULL, "
			"COURSE_ID INTEGER NOT NULL);";
		if (sqlite3_exec(db, req.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK) {
			cout << "Error creating tables! " << endl;
		}

	}
}

Logger::~Logger() {
	sqlite3_close(db);
}



void Logger::log(const string& message) {

	string req = "INSERT INTO Logs (message, time) VALUES ('" + message + "', datetime('now'));";

	if (sqlite3_exec(db, req.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK) {
		cout << "Error inserting logs! " << endl; 

	}
}

void Logger::saveAllData(vector<StudentClass>& students, vector<CourseClass>& courses) {
	if (!db) {
		cout << "Database cannot be opened!" << endl;
		return;
	}
	sqlite3_exec(db, "DELETE FROM Student_Courses;", nullptr, nullptr, nullptr);
	sqlite3_exec(db, "DELETE FROM Students;", nullptr, nullptr, nullptr);
	sqlite3_exec(db, "DELETE FROM Courses;", nullptr, nullptr, nullptr);

	for (auto& student : students) {
        string req = "INSERT INTO Students (ID, NAME, LASTNAME, AGE, AVG_GRADE) VALUES (" + to_string(student.getID()) + ", '" + student.getName() + "', '" + 
            student.getLastName() + "', " + to_string(student.getAge()) + ", " + to_string(student.CalculateAVGGrade()) + ");";
        
		if (sqlite3_exec(db, req.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK) {
			cout << "Error inserting student data! " << endl;
		}
    }
	for (auto& course : courses) {
		string req = "INSERT INTO Courses (ID, NAME) VALUES (" + to_string(course.getID()) + ", '" + course.getCourseName() + "');";
		if (sqlite3_exec(db, req.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK) {
			cout << "Error inserting course data! " << endl;
		}
		for (auto& student : course.getStudentsInCourse()) {

			string req = "INSERT INTO STUDENT_COURSES (STUDENT_ID, NAME, LASTNAME, AGE, COURSE_NAME, COURSE_ID) VALUES (" +
				to_string(student.getID()) + ", " + "'" + student.getName() + "', " + "'" + student.getLastName() + "', " +	to_string(student.getAge()) + ", " +
				"'" + course.getCourseName() + "', " + to_string(course.getID()) + ");";

			if (sqlite3_exec(db, req.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK) {
				cout << "Error inserting student-course data! " << endl;
			}
		}
	}

}