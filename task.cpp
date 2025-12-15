#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

struct Student {
    int student_id;
    string name;
    string major;
    int total_credits;
    double gpa;
    Student* next;
};

struct Course {
    string course_code;
    string course_name;
    int credits;
    int capacity;
    int enrolled_count;
    string* prerequisites;
    int prereq_count;
    Course* next;
};

struct Enrollment {
    int student_id;
    string course_code;
    char grade;
    string semester;
    Enrollment* next;
};

double get_grade_points(char grade);
Student* find_student(Student* student_list, int student_id);
Course* find_course(Course* course_list, const string& course_code);
void delete_all_students(Student*& head);
void delete_all_courses(Course*& head);
void delete_all_enrollments(Enrollment*& head);
void add_student(Student*& student_list, int id, const string& name, const string& major);
bool update_major(Student* student_list, int student_id, const string& new_major); 
void remove_student(Student*& student_list, Enrollment*& enrollment_list, int student_id);
void add_course(Course*& course_list, const string& code, const string& name, int credits, int capacity);
void add_prerequisite(Course* course, const string& prereq_code);
bool remove_course(Course*& course_list, Enrollment* enrollment_list, const string& course_code);
bool already_enrolled(Enrollment* enrollment_list, int student_id, const string& course_code);
bool check_prerequisites(Enrollment* enrollment_list, Course* course, int student_id);
bool check_credit_limit(Enrollment* enrollment_list, Course* course_list, int student_id, const string& semester, int new_course_credits);
bool enroll_student(Student* student_list, Course* course_list, Enrollment*& enrollment_list, int student_id, const string& course_code, const string& semester);
bool drop_course(Enrollment*& enrollment_list, Course* course_list, int student_id, const string& course_code);
bool assign_grade(Enrollment* enrollment_list, int student_id, const string& course_code, char grade);
void update_gpa(Student* student_list, Enrollment* enrollment_list, Course* course_list, int student_id);
void list_student_courses(Enrollment* enrollment_list, Course* course_list, int student_id, const string& semester);
void list_course_students(Enrollment* enrollment_list, Student* student_list, const string& course_code);
void generate_transcript(Student* student_list, Enrollment* enrollment_list, Course* course_list, int student_id);
ostream& operator<<(ostream& out, const Student& s);
void save_system(Student* student_list, Course* course_list, Enrollment* enrollment_list);
void load_system(Student*& student_list, Course*& course_list, Enrollment*& enrollment_list);

double get_grade_points(char grade) {
    switch (grade) {
        case 'A': return 4.0;
        case 'B': return 3.0;
        case 'C': return 2.0;
        case 'D': return 1.0;
        case 'F': return 0.0;
        default: return 0.0;
    }
}

Student* find_student(Student* student_list, int student_id) {
    Student* curr = student_list;
    while (curr != nullptr) {
        if (curr->student_id == student_id) return curr;
        curr = curr->next;
    }
    return nullptr;
}

Course* find_course(Course* course_list, const string& course_code) {
    Course* current = course_list;
    while (current != nullptr) {
        if (current->course_code == course_code) return current;
        current = current->next;
    }
    return nullptr;
}

void delete_all_students(Student*& head) {
    Student* current = head;
    while (current != nullptr) {
        Student* temp = current->next;
        delete current;
        current = temp;
    }
    head = nullptr;
}

void delete_all_courses(Course*& head) {
    Course* current = head;
    while (current != nullptr) {
        Course* temp = current->next;
        delete[] current->prerequisites;
        delete current;
        current = temp;
    }
    head = nullptr;
}

void delete_all_enrollments(Enrollment*& head) {
    Enrollment* current = head;
    while (current != nullptr) {
        Enrollment* temp = current->next;
        delete current;
        current = temp;
    }
    head = nullptr;
}

void add_student(Student*& student_list, int id, const string& name, const string& major) {
    if (find_student(student_list, id) != nullptr) {
        cout << "Error: Student with ID " << id << " already exists!" << endl;
        return;
    }
    Student* new_student = new Student;
    new_student->student_id = id;
    new_student->name = name;
    new_student->major = major;
    new_student->total_credits = 0;
    new_student->gpa = 0.0;
    new_student->next = student_list;
    student_list = new_student;
    cout << "Student " << name << " added." << endl;
}

bool update_major(Student* student_list, int student_id, const string& new_major) {
    Student* student = find_student(student_list, student_id);
    if (student != nullptr) {
        student->major = new_major;
        return true;
    }
    return false;
}

void remove_student(Student*& student_list, Enrollment*& enrollment_list, int student_id) {
    Student* current = student_list;
    Student* previous = nullptr;
    while (current != nullptr && current->student_id != student_id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        cout << "Student not found to remove." << endl;
        return;
    }
    if (previous == nullptr) {
        student_list = current->next;
    } else {
        previous->next = current->next;
    }
    delete current;

    Enrollment* enrollment_curr = enrollment_list;
    Enrollment* enrollment_prev = nullptr;
    while (enrollment_curr != nullptr) {
        if (enrollment_curr->student_id == student_id) {
            Enrollment* to_delete = enrollment_curr;
            if (enrollment_prev == nullptr) {
                enrollment_list = enrollment_curr->next;
                enrollment_curr = enrollment_list;
            } else {
                enrollment_prev->next = enrollment_curr->next;
                enrollment_curr = enrollment_curr->next;
            }
            delete to_delete;
        } else {
            enrollment_prev = enrollment_curr;
            enrollment_curr = enrollment_curr->next;
        }
    }
    cout << "Student " << student_id << " and records cleared." << endl;
}

void add_course(Course*& course_list, const string& code, const string& name, int credits, int capacity) {
    if (find_course(course_list, code) != nullptr) {
        cout << "Course " << code << " already exists." << endl;
        return;
    }
    Course* new_course = new Course;
    new_course->course_code = code;
    new_course->course_name = name;
    new_course->credits = credits;
    new_course->capacity = capacity;
    new_course->enrolled_count = 0;
    new_course->prerequisites = nullptr;
    new_course->prereq_count = 0;
    new_course->next = course_list;
    course_list = new_course;
    cout << "Course " << code << " added with capacity " << capacity << endl;
}

void add_prerequisite(Course* course, const string& prereq_code) {
    if (course == nullptr) return;
    int new_size = course->prereq_count + 1;
    string* new_prereqs = new string[new_size];
    for (int i = 0; i < course->prereq_count; i++) {
        new_prereqs[i] = course->prerequisites[i];
    }
    new_prereqs[course->prereq_count] = prereq_code;
    delete[] course->prerequisites;
    course->prerequisites = new_prereqs;
    course->prereq_count = new_size;
}

bool remove_course(Course*& course_list, Enrollment* enrollment_list, const string& course_code) {
    Enrollment* curr_enrollment = enrollment_list;
    while (curr_enrollment != nullptr) {
        if (curr_enrollment->course_code == course_code) {
            cout << "Course has active enrollments; removal failed." << endl;
            return false;
        }
        curr_enrollment = curr_enrollment->next;
    }
    
    Course* current = course_list;
    Course* previous = nullptr;
    while (current != nullptr && current->course_code != course_code) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;
    if (previous == nullptr) {
        course_list = current->next;
    } else {
        previous->next = current->next;
    }
    delete[] current->prerequisites;
    delete current;
    cout << "Course " << course_code << " removed." << endl;
    return true;
}

bool already_enrolled(Enrollment* enrollment_list, int student_id, const string& course_code) {
    Enrollment* curr = enrollment_list;
    while (curr != nullptr) {
        if (curr->student_id == student_id && curr->course_code == course_code) return true;
        curr = curr->next;
    }
    return false;
}

bool check_prerequisites(Enrollment* enrollment_list, Course* course, int student_id) {
    if (course == nullptr || course->prereq_count == 0) return true;
    for (int i = 0; i < course->prereq_count; i++) {
        bool prereq_met = false;
        string required_course = course->prerequisites[i];
        Enrollment* current_e = enrollment_list;
        while (current_e != nullptr) {
            if (current_e->student_id == student_id && current_e->course_code == required_course) {
                if (current_e->grade == 'A' || current_e->grade == 'B' || current_e->grade == 'C') {
                    prereq_met = true;
                    break;
                }
            }
            current_e = current_e->next;
        }
        if (!prereq_met) {
            cout << "Prereq not passed: " << required_course << endl;
            return false;
        }
    }
    return true;
}

bool check_credit_limit(Enrollment* enrollment_list, Course* course_list, int student_id, const string& semester, int new_course_credits) {
    int current_semester_credits = 0;
    Enrollment* curr = enrollment_list;
    while (curr != nullptr) {
        if (curr->student_id == student_id && curr->semester == semester) {
            Course* enrolled_course = find_course(course_list, curr->course_code);
            if (enrolled_course != nullptr) current_semester_credits += enrolled_course->credits;
        }
        curr = curr->next;
    }
    int total_after_enrollment = current_semester_credits + new_course_credits;
    if (total_after_enrollment > 18) {
        cout << "Credit limit (18) exceeded: " << total_after_enrollment << " credits." << endl;
        return false;
    }
    return true;
}

bool enroll_student(Student* student_list, Course* course_list, Enrollment*& enrollment_list, int student_id, const string& course_code, const string& semester) {
    Student* student = find_student(student_list, student_id);
    Course* course = find_course(course_list, course_code);
    if (student == nullptr) { cout << "Student not found." << endl; return false; }
    if (course == nullptr) { cout << "Course not found." << endl; return false; }
    if (already_enrolled(enrollment_list, student_id, course_code)) { cout << "Already enrolled." << endl; return false; }
    if (!check_prerequisites(enrollment_list, course, student_id)) return false;
    if (!check_credit_limit(enrollment_list, course_list, student_id, semester, course->credits)) return false;
    if (course->enrolled_count >= course->capacity) {
        cout << "Course is full!" << endl;
        return false;
    }
    Enrollment* new_enrollment = new Enrollment;
    new_enrollment->student_id = student_id;
    new_enrollment->course_code = course_code;
    new_enrollment->grade = 'P';
    new_enrollment->semester = semester;
    new_enrollment->next = enrollment_list;
    enrollment_list = new_enrollment;
    course->enrolled_count++;
    cout << "Enrollment successful for " << student_id << " in " << course_code << endl;
    return true;
}

bool drop_course(Enrollment*& enrollment_list, Course* course_list, int student_id, const string& course_code) {
    Enrollment* curr = enrollment_list;
    Enrollment* prev = nullptr;
    Course* course = find_course(course_list, course_code);
    while (curr != nullptr && (curr->student_id != student_id || curr->course_code != course_code)) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) { cout << "Enrollment not found." << endl; return false; }
    if (prev == nullptr) {
        enrollment_list = curr->next;
    } else {
        prev->next = curr->next;
    }
    if (course != nullptr && course->enrolled_count > 0) course->enrolled_count--;
    delete curr;
    cout << "Dropped course " << course_code << " for student " << student_id << endl;
    return true;
}

bool assign_grade(Enrollment* enrollment_list, int student_id, const string& course_code, char grade) {
    if (grade != 'A' && grade != 'B' && grade != 'C' && grade != 'D' && grade != 'F' && grade != 'W' && grade != 'P') {
        cout << "Invalid grade." << endl;
        return false;
    }
    Enrollment* current = enrollment_list;
    while (current != nullptr) {
        if (current->student_id == student_id && current->course_code == course_code) {
            current->grade = grade;
            cout << "Grade set to " << grade << " for " << course_code << endl;
            return true;
        }
        current = current->next;
    }
    cout << "Enrollment record not found." << endl;
    return false;
}

void update_gpa(Student* student_list, Enrollment* enrollment_list, Course* course_list, int student_id) {
    Student* student = find_student(student_list, student_id);
    if (student == nullptr) return;
    double total_quality_points = 0.0;
    int total_attempted_credits = 0;
    int total_completed_credits = 0;
    Enrollment* current = enrollment_list;
    while (current != nullptr) {
        if (current->student_id == student_id) {
            Course* course = find_course(course_list, current->course_code);
            if (course != nullptr) {
                int credits = course->credits;
                char grade = current->grade;
                double points = get_grade_points(grade);
                if (grade != 'W' && grade != 'P') {
                    total_attempted_credits += credits;
                    total_quality_points += points * credits;
                    if (points >= 2.0) total_completed_credits += credits;
                }
            }
        }
        current = current->next;
    }
    if (total_attempted_credits > 0) student->gpa = total_quality_points / total_attempted_credits;
    else student->gpa = 0.0;
    student->total_credits = total_completed_credits;
}

void list_student_courses(Enrollment* enrollment_list, Course* course_list, int student_id, const string& semester) {
    cout << "\n--- Student " << student_id << "'s Courses in " << semester << " ---" << endl;
    bool found_any = false;
    Enrollment* current = enrollment_list;
    while (current != nullptr) {
        if (current->student_id == student_id && current->semester == semester) {
            Course* course = find_course(course_list, current->course_code);
            if (course != nullptr) {
                cout << course->course_code << " - " << course->course_name << " (Credits: " << course->credits << ", Grade: " << current->grade << ")" << endl;
                found_any = true;
            }
        }
        current = current->next;
    }
    if (!found_any) cout << "No current enrollments found." << endl;
    cout << "--------------------------------------" << endl;
}

void list_course_students(Enrollment* enrollment_list, Student* student_list, const string& course_code) {
    cout << "\n--- Roster for " << course_code << " ---" << endl;
    bool found_any = false;
    Enrollment* curr = enrollment_list;
    while (curr != nullptr) {
        if (curr->course_code == course_code) {
            Student* student = find_student(student_list, curr->student_id);
            if (student != nullptr) {
                cout << student->student_id << ", " << student->name << " | Grade: " << curr->grade << " (" << curr->semester << ")" << endl;
                found_any = true;
            }
        }
        curr = curr->next;
    }
    if (!found_any) cout << "Course has no students." << endl;
    cout << "----------------------------------" << endl;
}

void generate_transcript(Student* student_list, Enrollment* enrollment_list, Course* course_list, int student_id) {
    Student* student = find_student(student_list, student_id);
    if (student == nullptr) {
        cout << "Student not found!" << endl;
        return;
    }
    cout << "\n*** Official Transcript for " << student->name << " ***" << endl;
    cout << *student << endl;
    cout << "--- Course History ---" << endl;
    
    Enrollment* current = enrollment_list;
    while (current != nullptr) {
        if (current->student_id == student_id) {
            Course* course = find_course(course_list, current->course_code);
            if (course != nullptr) {
                cout << left << setw(10) << current->course_code
                     << " | " << setw(20) << course->course_name
                     << " | " << setw(5) << course->credits
                     << " | " << setw(2) << current->grade
                     << " | " << current->semester << endl;
            }
        }
        current = current->next;
    }
    cout << "***********************************" << endl;
}

ostream& operator<<(ostream& out, const Student& s) {
    out << "ID: " << s.student_id << ", Name: " << s.name << ", Major: " << s.major
        << ", Credits: " << s.total_credits << ", GPA: " << fixed << setprecision(2) << s.gpa;
    return out;
}

void save_system(Student* student_list, Course* course_list, Enrollment* enrollment_list) {
    ofstream student_file("students.txt");
    Student* current_s = student_list;
    while (current_s != nullptr) {
        student_file << current_s->student_id << "," << current_s->name << ","
                     << current_s->major << "," << current_s->total_credits << ","
                     << current_s->gpa << endl;
        current_s = current_s->next;
    }
    student_file.close();
    
    ofstream course_file("courses.txt");
    Course* current_c = course_list;
    while (current_c != nullptr) {
        course_file << current_c->course_code << "," << current_c->course_name << ","
                     << current_c->credits << "," << current_c->capacity << ",";
        for (int i = 0; i < current_c->prereq_count; i++) {
            course_file << current_c->prerequisites[i];
            if (i < current_c->prereq_count - 1) course_file << ";";
        }
        course_file << endl;
        current_c = current_c->next;
    }
    course_file.close();
    
    ofstream enrollment_file("enrollments.txt");
    Enrollment* current_e = enrollment_list;
    while (current_e != nullptr) {
        enrollment_file << current_e->student_id << "," << current_e->course_code << ","
                         << current_e->grade << "," << current_e->semester << endl;
        current_e = current_e->next;
    }
    enrollment_file.close();
    cout << "Data saved to files." << endl;
}

void load_system(Student*& student_list, Course*& course_list, Enrollment*& enrollment_list) {
    delete_all_students(student_list);
    delete_all_courses(course_list);
    delete_all_enrollments(enrollment_list);
    
    ifstream student_file("students.txt");
    string line;
    while (getline(student_file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        int id, credits;
        double gpa;
        string name, major;
        getline(ss, token, ','); id = stoi(token);
        getline(ss, name, ',');
        getline(ss, major, ',');
        getline(ss, token, ','); credits = stoi(token);
        getline(ss, token, ','); gpa = stod(token);
        add_student(student_list, id, name, major);
        Student* s = find_student(student_list, id);
        if (s != nullptr) {
            s->total_credits = credits;
            s->gpa = gpa;
        }
    }
    student_file.close();
    
    ifstream course_file("courses.txt");
    while (getline(course_file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string code, name, prereqs_str, token;
        int credits, capacity;
        getline(ss, code, ',');
        getline(ss, name, ',');
        getline(ss, token, ','); credits = stoi(token);
        getline(ss, token, ','); capacity = stoi(token);
        getline(ss, prereqs_str);
        add_course(course_list, code, name, credits, capacity);
        if (!prereqs_str.empty()) {
            Course* course = find_course(course_list, code);
            if (course != nullptr) {
                stringstream prereq_ss(prereqs_str);
                string prereq;
                while (getline(prereq_ss, prereq, ';')) {
                    if (!prereq.empty()) add_prerequisite(course, prereq);
                }
            }
        }
    }
    course_file.close();
    
    ifstream enrollment_file("enrollments.txt");
    while (getline(enrollment_file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token, code, semester;
        int id;
        char grade;
        getline(ss, token, ','); id = stoi(token);
        getline(ss, code, ',');
        getline(ss, token, ','); grade = token[0];
        getline(ss, semester);
        Enrollment* new_enrollment = new Enrollment;
        new_enrollment->student_id = id;
        new_enrollment->course_code = code;
        new_enrollment->grade = grade;
        new_enrollment->semester = semester;
        new_enrollment->next = enrollment_list;
        enrollment_list = new_enrollment;
        Course* c = find_course(course_list, code);
        if (c != nullptr) c->enrolled_count++;
    }
    enrollment_file.close();
    cout << "Data loaded successfully." << endl;
}

int main() {
    Student* student_list = nullptr;
    Course* course_list = nullptr;
    Enrollment* enrollment_list = nullptr;
    int choice = 0;
    int student_id;
    string student_name, major, course_code, course_name, semester, prereq;
    char grade;
    int credits, capacity;
    
    cout << "=== University Course Registration System ===" << endl;

    do {
        cout << "1. Load data" << endl;
        cout << "2. Save data" << endl;
        cout << "3. Add student" << endl;
        cout << "4. Add course" << endl;
        cout << "5. Enroll student" << endl;
        cout << "6. Drop course" << endl;
        cout << "7. Assign grade" << endl;
        cout << "8. List student courses (by semester)" << endl;
        cout << "9. List course roster" << endl;
        cout << "10. View transcript" << endl;
        cout << "11. Remove student" << endl;
        cout << "12. Exit" << endl;
        cout << "-----------------" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        // Input handling for choice
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice! Please enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                load_system(student_list, course_list, enrollment_list);
                break;
            case 2:
                save_system(student_list, course_list, enrollment_list);
                break;
            case 3:
                cout << "Enter student ID: ";
                while (!(cin >> student_id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID! Enter an integer: ";
                }
                cin.ignore(); // remove newline
                cout << "Enter student name: "; getline(cin, student_name);
                cout << "Enter major: "; getline(cin, major);
                add_student(student_list, student_id, student_name, major);
                break;
            case 4:
                cout << "Enter course code: "; cin >> course_code;
                cin.ignore(); // remove newline
                cout << "Enter course name: "; getline(cin, course_name);
                cout << "Enter credits: ";
                while (!(cin >> credits)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid credits! Enter an integer: ";
                }
                cout << "Enter capacity: ";
                while (!(cin >> capacity)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid capacity! Enter an integer: ";
                }
                add_course(course_list, course_code, course_name, credits, capacity);
                char add_prereq_choice;
                cout << "Add prereq? (y/n): "; cin >> add_prereq_choice;
                if (add_prereq_choice == 'Y' || add_prereq_choice == 'y') {
                    cout << "Enter prereq code: "; cin >> prereq;
                    Course* c = find_course(course_list, course_code);
                    if (c != nullptr) add_prerequisite(c, prereq);
                }
                break;
            case 5:
                cout << "Enter student ID: ";
                while (!(cin >> student_id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID! Enter an integer: ";
                }
                cout << "Enter course code: "; cin >> course_code;
                cout << "Enter semester: "; cin >> semester;
                enroll_student(student_list, course_list, enrollment_list, student_id, course_code, semester);
                break;
            case 6:
                cout << "Enter student ID: ";
                while (!(cin >> student_id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID! Enter an integer: ";
                }
                cout << "Enter course code to drop: "; cin >> course_code;
                drop_course(enrollment_list, course_list, student_id, course_code);
                break;
            case 7:
                cout << "Enter student ID: ";
                while (!(cin >> student_id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID! Enter an integer: ";
                }
                cout << "Enter course code: "; cin >> course_code;
                cout << "Enter grade (A-F,W,P): "; cin >> grade;
                if (assign_grade(enrollment_list, student_id, course_code, grade)) {
                    update_gpa(student_list, enrollment_list, course_list, student_id);
                }
                break;
            case 8:
                cout << "Enter student ID: ";
                while (!(cin >> student_id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID! Enter an integer: ";
                }
                cout << "Enter semester: "; cin >> semester;
                list_student_courses(enrollment_list, course_list, student_id, semester);
                break;
            case 9:
                cout << "Enter course code: "; cin >> course_code;
                list_course_students(enrollment_list, student_list, course_code);
                break;
            case 10:
                cout << "Enter student ID for transcript: ";
                while (!(cin >> student_id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID! Enter an integer: ";
                }
                generate_transcript(student_list, enrollment_list, course_list, student_id);
                break;
            case 11:
                cout << "Enter student ID to remove: ";
                while (!(cin >> student_id)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid ID! Enter an integer: ";
                }
                remove_student(student_list, enrollment_list, student_id);
                break;
            case 12:
                cout << "Exiting system. Running memory cleanup..." << endl;
                delete_all_students(student_list);
                delete_all_courses(course_list);
                delete_all_enrollments(enrollment_list);
                break;
            default:
                cout << "Choice must be between 1 and 12." << endl;
                break;
        }
    } while (choice != 12);
    return 0;
}




