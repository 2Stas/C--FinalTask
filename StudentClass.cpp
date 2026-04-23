#include "StudentClass.h"

using namespace std;

int StudentClass::lastId = 0;

StudentClass::StudentClass(string name, string lastName, int age, string courseName, vector<int> grades)
	: name(name), lastName(lastName), age(age), courseName(courseName), grades(grades) {
	this->id = ++lastId;
}
StudentClass::StudentClass(string name, string lastName, int age, vector<int> grades)
	: name(name), lastName(lastName), age(age), grades(grades) {
	this->id = ++lastId;
}

int StudentClass::getID() {
	return id;
}

string StudentClass::getName() {
	return name;
}

string StudentClass::getLastName() {
	return lastName;
}

int StudentClass::getAge() {
	return age;
}

string StudentClass::getCourseName() {
	return courseName;
}

vector<int>& StudentClass::getGrades() {
	return grades;
}

void StudentClass::setName(string& name) {
	this->name = name;
}

void StudentClass::setLastName(string& lastName) {
	this->lastName = lastName;
}

void StudentClass::setAge(int age) {
	this->age = age;
}

void StudentClass::setCourseName(string courseName) {
	this->courseName = courseName;
}

void StudentClass::setGrades(int grade) {
	this->grades.push_back(grade);
}

double StudentClass::CalculateAVGGrade() {
	if (grades.empty()) {
		return 0;
	}
	int sum = 0;
	for (int grade : grades) {
		sum += grade;
	}
	double avg = static_cast<double>(sum) / grades.size();
	return avg;
}