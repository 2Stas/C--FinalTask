#pragma once
#include <string>
#include <iostream>
#include "sqlite3/sqlite3.h"
#include "StudentClass.h"
#include "CourseClass.h"

using namespace std;

class Logger {
	string dbName;
	sqlite3* db;
public:
	Logger(string dbName);
	~Logger();

	void log(const string& message);
	//у мене логер получився чуть-чуть похожим на якійсь менеджер баз даних✌️
	void saveAllData(vector<StudentClass>& students, vector<CourseClass>& courses);

};