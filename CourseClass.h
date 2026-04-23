#pragma once
#include "StudentClass.h"

using namespace std;

class CourseClass
{
	static int lastId;
	int	id;
	string courseName;
	vector<StudentClass> studentsInCourse;
public:
	CourseClass(string courseName, const vector<StudentClass>& studentsInCourse);

	string getCourseName();
	int getID();

	void setName(string& courseName);

	vector<StudentClass>& getStudentsInCourse();

	

};