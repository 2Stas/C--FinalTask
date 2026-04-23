#include "CourseClass.h"	

using namespace std;

int CourseClass::lastId = 0;

CourseClass::CourseClass(string courseName, const vector<StudentClass>& studentsInCourse)
	: courseName(courseName), studentsInCourse(studentsInCourse) {
	this->id = ++lastId;
}

int CourseClass::getID() {
	return id;
}

string CourseClass::getCourseName() {
	return courseName;
}

vector<StudentClass>& CourseClass::getStudentsInCourse() {
	return studentsInCourse;
}

void CourseClass::setName(string& courseName) {
	this->courseName = courseName;
}


