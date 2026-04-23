#pragma once
#include <string>
#include <iostream>
#include <vector>

using namespace std;

class StudentClass
{
	static int lastId;
	int id;
	string name;
	string lastName;
	int age;
	string courseName;
	vector<int> grades;

public:
	StudentClass(string name, string lastName, int age, string courseName, vector<int> grades);
	StudentClass(string name, string lastName, int age, vector<int> grades);

	int getID();
	string getName();
	string getLastName();
	int getAge();
	string getCourseName();
	vector<int>& getGrades();

	void setName(string& name);
	void setLastName(string& lastName);
	void setAge(int  age);
	void setCourseName(string courseName);
	void setGrades(int grade);


	double CalculateAVGGrade();
};