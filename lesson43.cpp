#include <iostream>
#include "GeneralClass.h"

using namespace std;

int main()
{
	GeneralClass system;


	while (true) {


		int choice;
		cout << endl << endl << "1. Add student" << endl;
		cout << "2. Edit student" << endl;
		cout << "3. Add course" << endl;
		cout << "4. Add student to course" << endl;
		cout << "5. Add grade" << endl;
		cout << "6. Edit grade" << endl;
		cout << "7. Calculate AVG grade for student" << endl;
		cout << "8.view students rating" << endl;
		cout << "9. view list of students in course" << endl;
		cout << "10. Find student by name" << endl;
		cout << "11. filter students by AVG grade" << endl;
		cout << "12. view list of best students" << endl;
		cout << "Your choice: ";
		cin >> choice;
		cout << endl << endl;
		int id, age, grade, newGrade;
		string name, lastName, courseName;
		switch (choice)
		{
			case 1: {
				cout << "Enter student name: ";
				cin >> name;
				cout << "Enter student last name: ";
				cin >> lastName;
				cout << "Enter student age: ";
				cin >> age;

				StudentClass student(name, lastName, age, vector<int>{});
				system.addStudent(student);
				break;
			}
			case 2:{
				cout << "Enter student ID to edit: ";
				cin >> id;
				system.editStudent(id);
				break;
			}
			case 3: {
				cout << "Enter course name: ";
				cin >> courseName;
				CourseClass course(courseName, vector<StudentClass>{});
				system.addCourse(course);
				break;
			}
			case 4: {
				int courseID;
				cout << "Enter student ID: ";
				cin >> id;
				cout << "Enter course ID: ";
				cin >> courseID;
				system.addStudentToCourse(id, courseID);
				break;
			}
			case 5: {
				cout << "Enter student ID: ";
				cin >> id;
				cout << "Enter grade to add: ";
				cin >> grade;
				system.addGrade(id, grade);
				break;
			}
			case 6: {
				cout << "Enter student ID: ";
				cin >> id;
				cout << "Enter grade to edit: ";
				cin >> grade;
				cout << "Enter new grade: ";
				cin >> newGrade;
				system.editGrade(id, grade, newGrade);
				break;
			}
			case 7: {
				cout << "Enter student ID: ";
				cin >> id;
				cout << "AVG grade: " << system.CalculateAVGGrade(id) << endl << endl;

				break;
			}
			case 8: {
				system.showStudentsRating();
				break;
			}
			case 9: {
				int courseID;
				cout << "Enter course ID: ";
				cin >> courseID;
				system.showStudentsInCourse(courseID);
				break;
			}

			case 10: {
				cout << "Enter student name: ";
				cin >> name;
				system.searchStudentByName(name);
				break;
			}
			case 11: {
				cout << "Enter grade to filter students: ";
				cin >> grade;
				system.filterStudentsByAVGGrade(grade);
				break;
			}
			case 12: {
				system.topStudents();
				break;
			}
			default:
				return 0;
		}


	}

}