#include "GeneralClass.h"
#include <iostream>

using namespace std;



void GeneralClass::addStudent(StudentClass& student) {
    for (auto& exStudent : students) {

        if (exStudent.getName() == student.getName() && 
            exStudent.getLastName() == student.getLastName()) {
            
            cout << "This student already exists!" << endl << endl;
            logger.log("Attempted to add duplicate student: " + student.getName());
            return;
        }
    }
    students.push_back(student);
    logger.log("Added student: " + student.getName() + " with ID: " + to_string(student.getID()));
    logger.saveAllData(students, courses);
    
    cout << "Student added successfully." << endl << endl;
}

void GeneralClass::editStudent(int studentID) {
	bool found = false;
	for (auto& student : students) {
		if (student.getID() == studentID) {
			string name, lastName;
			int age;
			cout << "Enter new name: ";
			cin >> name;
			cout << "Enter new last name: ";
			cin >> lastName;
			cout << "Enter new age: ";
			cin >> age;
			for (auto& otherStudent : students) {
				if(otherStudent.getID() != studentID && otherStudent.getName() == name && otherStudent.getLastName() == lastName) {
					cout << "Another student with name " << name << " " << lastName << " already exists." << endl << endl;
					logger.log("Attempted to edit student to duplicate name: " + name + " " + lastName);
					return;
				}
			}

			student.setName(name);
			student.setLastName(lastName);
			student.setAge(age);
			logger.log("Edited student: " + student.getName() + " " + student.getLastName() + " with ID: " + to_string(student.getID()));
			found = true;
		}
			
	}

	if (found) {
		logger.saveAllData(students, courses);
	}
	else {
		cout << "Student with ID " << studentID << " not found." << endl << endl;
	}
}

void GeneralClass::addCourse(CourseClass& course) {
	courses.push_back(course);
	logger.log("Added course: " + course.getCourseName() + " with ID: " + to_string(course.getID()));
	logger.saveAllData(students, courses);
}

void GeneralClass::addStudentToCourse(int studentID, int courseID) {
	StudentClass* tempStudent = nullptr;
	for (auto& s : students) {
		if (s.getID() == studentID) {
			tempStudent = &s;
			break;
		}
	}
	if(!tempStudent) {
		cout << "Student with ID " << studentID << " not found" << endl << endl;
		return;
	}



	for (auto& course : courses) {
		if (course.getID() == courseID) {
			for (auto& student : course.getStudentsInCourse()) {
				if(student.getID() == studentID) {
					cout << "Student with ID " << studentID << " is already in course " << course.getCourseName() << endl << endl;
					return;
				}
			}
			course.getStudentsInCourse().push_back(*tempStudent);
			logger.log("Added student: " + tempStudent->getName() + " " + tempStudent->getLastName() + " with ID: " + to_string(tempStudent->getID()) + " to course: " + course.getCourseName());
			cout << "Student with ID " << studentID << " added to course " << course.getCourseName() << endl << endl;
			return;
		}
		
	}
	cout << "Course with ID " << courseID << " not found" << endl << endl;
}

void GeneralClass::addGrade(int studentID, int grade) {
	for (auto& student : students) {
		if (student.getID() == studentID) {
			student.setGrades(grade);
			logger.log("Added grade: " + to_string(grade) + " for student: " + student.getName() + " " + student.getLastName());
			logger.saveAllData(students, courses);
			return;
		}
		cout << "Student with id " << studentID << " not found." << endl << endl;
		
	}
}

void GeneralClass::editGrade(int studentID, int gradeIndex, int newGrade) {
	for (auto& student : students) {
		if (student.getID() == studentID) {
			if (gradeIndex >= 0 && gradeIndex < student.getGrades().size()) {
				student.getGrades()[gradeIndex] = newGrade;
				logger.log("Edited grade at index: " + to_string(gradeIndex) + " for student: " + student.getName() + " " + student.getLastName() + " to new grade: " + to_string(newGrade));
				logger.saveAllData(students, courses);
				return;
			}
			else {
				cout << "Invalid grade index." << endl << endl;
				return;
			}
		}
		cout << "Student with id " << studentID << " not found." << endl << endl;
		
	}
}

void GeneralClass::showStudentsRating() {
	for (auto& student : students) {
		cout << "Student: " << student.getName() << " " << student.getLastName() << ", AVG Grade: " << student.CalculateAVGGrade() << endl << endl;
		logger.log("Displayed rating for student: " + student.getName() + " " + student.getLastName() + " with AVG Grade: " + to_string(student.CalculateAVGGrade()));
	}
}

StudentClass* GeneralClass::searchStudentByName(string& name) {
	for (auto& student : students) {
		if (student.getName() == name) {
			cout << "Student found: " << "id:" << student.getID() << " " << student.getName() << " " << student.getLastName() << " age: " << student.getAge() << " course:" << student.getCourseName() << endl << endl;
			logger.log("Searched for student by name: " + name + " Found: " + student.getName() + " " + student.getLastName() + " with ID: " + to_string(student.getID()));
			return &student;
		}
		
	}
	cout << "Student with name " << name << " not found." << endl << endl;
	return nullptr;
}

void GeneralClass::filterStudentsByAVGGrade(int grade) {
	for (auto& student : students) {

		if (student.CalculateAVGGrade() >= grade) {
			cout << "Student: " << student.getName() << " " << student.getLastName() << ", AVG Grade: " << student.CalculateAVGGrade() << endl << endl;
			logger.log("Filtered student: " + student.getName() + " " + student.getLastName() + " with AVG Grade: " + to_string(student.CalculateAVGGrade()));
		}

		
	}
}

void GeneralClass::topStudents() {
	vector<StudentClass> topStudents;
	for (auto& student : students) {
		if (student.CalculateAVGGrade() >= 75) {
			topStudents.push_back(student);
		}
	}
	cout << "Top Students:" << endl;
	for (auto& student : topStudents) {
		cout << "Student: " << student.getName() << " " << student.getLastName() << ", AVG Grade: " << student.CalculateAVGGrade() << endl << endl;
		logger.log("Top student: " + student.getName() + " " + student.getLastName() + " with AVG Grade: " + to_string(student.CalculateAVGGrade()));
	}
}

void GeneralClass::showStudentsInCourse(int courseID) {
	for (auto& course : courses) {
		if (course.getID() == courseID) {
			cout << "Students in course " << course.getCourseName() << ":" << endl;
			for (auto& student : course.getStudentsInCourse()) {
				cout << "Student: " << student.getName() << " " << student.getLastName() << ", AVG Grade: " << student.CalculateAVGGrade() << endl << endl;
			}
			logger.log("Displayed students in course: " + course.getCourseName() + " with ID: " + to_string(course.getID()));
			return;
		}
		cout << "Course with ID " << courseID << " not found." << endl << endl;
		
	}
}

double GeneralClass::CalculateAVGGrade(int studentID)
{
	for (auto& stud : students) {
		if (stud.getID() == studentID) {
			return stud.CalculateAVGGrade();
			logger.log("Calculated AVG grade for student: " + stud.getName() + " " + stud.getLastName() + " with ID: " + to_string(stud.getID()) + ". AVG Grade: " + to_string(stud.CalculateAVGGrade()));
		}
	}

	return 0.0; 
}
void GeneralClass::viewBestStudents() {
	vector<StudentClass> bestStudents;
	for (auto& student : students) {
		if (student.CalculateAVGGrade() >= 90) {
			bestStudents.push_back(student);
		}
	}
	cout << "Best Students:" << endl;
	for (auto& student : bestStudents) {
		if (student.CalculateAVGGrade() >= 90) {
			cout << "Student: " << student.getName() << " " << student.getLastName() << ", AVG Grade: " << student.CalculateAVGGrade() << endl << endl;
			logger.log("Best student: " + student.getName() + " " + student.getLastName() + " with AVG Grade: " + to_string(student.CalculateAVGGrade()));
		}
	}
}	