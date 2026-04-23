#pragma once
#include <vector>
#include "StudentClass.h"
#include "CourseClass.h"
#include "Logger.h"

class GeneralClass
{
	vector<StudentClass> students;
	vector<CourseClass> courses;
	Logger logger;

public:
	GeneralClass() : logger("log_File.db") {}

	void addStudent(StudentClass& student);
	void editStudent(int studentID);
	void addCourse(CourseClass& course);
	void addStudentToCourse(int studentID, int courseID);
	void addGrade(int studentID, int grade);
	void editGrade(int studentID, int gradeIndex, int newGrade);

	void showStudentsRating();
	void showStudentsInCourse(int courseID);
	StudentClass* searchStudentByName(string& name);
	void filterStudentsByAVGGrade(int grade);
	void topStudents();

	double CalculateAVGGrade(int studentID);

	void viewBestStudents();
};