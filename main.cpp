// Smart Campus Management System (SCMS) - Original educational rebuild
// Inspired by the high-level module structure of public C++ OOP campus projects.
// This implementation is independently written for learning and demonstration.
// Build: g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o scms

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

const string DATA_DIR = "data";

// --------------------------- General utilities ----------------------------

string cleanField(string value) {
    // The simple text-file format uses | as a field separator.
    // Replace it in user input so one name cannot corrupt the record format.
    replace(value.begin(), value.end(), '|', '/');
    return value;
}

vector<string> split(const string& line, char delimiter = '|') {
    vector<string> fields;
    string field;
    stringstream ss(line);
    while (getline(ss, field, delimiter)) fields.push_back(field);
    // Preserve a final empty field, if present.
    if (!line.empty() && line.back() == delimiter) fields.emplace_back();
    return fields;
}

int parseInt(const string& value, int fallback = 0) {
    try {
        size_t used = 0;
        int result = stoi(value, &used);
        return used == value.size() ? result : fallback;
    } catch (...) {
        return fallback;
    }
}

double parseDouble(const string& value, double fallback = 0.0) {
    try {
        size_t used = 0;
        double result = stod(value, &used);
        return used == value.size() ? result : fallback;
    } catch (...) {
        return fallback;
    }
}

string readLine(const string& prompt, bool allowBlank = false) {
    while (true) {
        cout << prompt;
        string value;
        getline(cin, value);
        value = cleanField(value);
        if (allowBlank || !value.empty()) return value;
        cout << "This field cannot be empty. Please try again.\n";
    }
}

int readInt(const string& prompt) {
    while (true) {
        string line = readLine(prompt);
        try {
            size_t used = 0;
            int value = stoi(line, &used);
            if (used == line.size()) return value;
        } catch (...) {}
        cout << "Please enter a valid whole number.\n";
    }
}

double readDouble(const string& prompt) {
    while (true) {
        string line = readLine(prompt);
        try {
            size_t used = 0;
            double value = stod(line, &used);
            if (used == line.size() && isfinite(value)) return value;
        } catch (...) {}
        cout << "Please enter a valid number.\n";
    }
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    string ignored;
    getline(cin, ignored);
}

void heading(const string& title) {
    cout << "\n============================================================\n";
    cout << "  " << title << "\n";
    cout << "============================================================\n";
}

// ---------------------------- Person hierarchy ---------------------------

class Person {
private:
    string id_;
    string name_;
    string email_;

public:
    Person(string id, string name, string email)
        : id_(cleanField(move(id))), name_(cleanField(move(name))), email_(cleanField(move(email))) {}
    virtual ~Person() = default;

    const string& id() const { return id_; }
    const string& name() const { return name_; }
    const string& email() const { return email_; }

    virtual string role() const = 0;
    virtual bool isStudent() const { return false; }
    virtual string serialize() const = 0;
    virtual void display() const = 0;
};

class Student : public Person {
private:
    string program_;
    double gpa_;

public:
    Student(string id, string name, string email, string program, double gpa)
        : Person(move(id), move(name), move(email)), program_(cleanField(move(program))), gpa_(gpa) {
        if (gpa_ < 0.0 || gpa_ > 10.0) throw invalid_argument("GPA must be between 0 and 10.");
    }

    string role() const override { return "Student"; }
    bool isStudent() const override { return true; }
    const string& program() const { return program_; }
    double gpa() const { return gpa_; }

    string serialize() const override {
        ostringstream out;
        out << "Student|" << id() << '|' << name() << '|' << email() << '|'
            << program_ << '|' << setprecision(10) << gpa_;
        return out.str();
    }

    void display() const override {
        cout << left << setw(13) << role() << " | ID: " << setw(12) << id()
             << " | Name: " << setw(22) << name() << " | Program: " << setw(14) << program_
             << " | GPA: " << fixed << setprecision(2) << gpa_ << " / 10\n";
    }
};

class GraduateStudent : public Student {
private:
    string researchArea_;

public:
    GraduateStudent(string id, string name, string email, string program, double gpa, string researchArea)
        : Student(move(id), move(name), move(email), move(program), gpa),
          researchArea_(cleanField(move(researchArea))) {}

    string role() const override { return "Graduate Student"; }
    const string& researchArea() const { return researchArea_; }

    string serialize() const override {
        ostringstream out;
        out << "GraduateStudent|" << id() << '|' << name() << '|' << email() << '|'
            << program() << '|' << setprecision(10) << gpa() << '|' << researchArea_;
        return out.str();
    }

    void display() const override {
        cout << left << setw(17) << role() << " | ID: " << setw(12) << id()
             << " | Name: " << setw(22) << name() << " | Program: " << setw(12) << program()
             << " | GPA: " << fixed << setprecision(2) << gpa()
             << " | Research: " << researchArea_ << '\n';
    }
};

class Faculty : public Person {
private:
    string department_;

public:
    Faculty(string id, string name, string email, string department)
        : Person(move(id), move(name), move(email)), department_(cleanField(move(department))) {}

    string role() const override { return "Faculty"; }
    const string& department() const { return department_; }

    string serialize() const override {
        return "Faculty|" + id() + '|' + name() + '|' + email() + '|' + department_;
    }

    void display() const override {
        cout << left << setw(17) << role() << " | ID: " << setw(12) << id()
             << " | Name: " << setw(22) << name() << " | Department: " << department_ << '\n';
    }
};

class Staff : public Person {
private:
    string department_;
    string jobTitle_;

public:
    Staff(string id, string name, string email, string department, string jobTitle)
        : Person(move(id), move(name), move(email)), department_(cleanField(move(department))),
          jobTitle_(cleanField(move(jobTitle))) {}

    string role() const override { return "Staff"; }

    string serialize() const override {
        return "Staff|" + id() + '|' + name() + '|' + email() + '|' + department_ + '|' + jobTitle_;
    }

    void display() const override {
        cout << left << setw(17) << role() << " | ID: " << setw(12) << id()
             << " | Name: " << setw(22) << name() << " | Department: " << setw(15) << department_
             << " | Job: " << jobTitle_ << '\n';
    }
};

class PersonManager {
private:
    vector<unique_ptr<Person>> people_;
    const string file_ = DATA_DIR + "/person_records.txt";

public:
    void load() {
        people_.clear();
        ifstream in(file_);
        string line;
        while (getline(in, line)) {
            auto f = split(line);
            try {
                if (f.size() >= 6 && f[0] == "Student") {
                    people_.push_back(make_unique<Student>(f[1], f[2], f[3], f[4], parseDouble(f[5])));
                } else if (f.size() >= 7 && f[0] == "GraduateStudent") {
                    people_.push_back(make_unique<GraduateStudent>(f[1], f[2], f[3], f[4], parseDouble(f[5]), f[6]));
                } else if (f.size() >= 5 && f[0] == "Faculty") {
                    people_.push_back(make_unique<Faculty>(f[1], f[2], f[3], f[4]));
                } else if (f.size() >= 6 && f[0] == "Staff") {
                    people_.push_back(make_unique<Staff>(f[1], f[2], f[3], f[4], f[5]));
                }
            } catch (...) {
                // Ignore a malformed record rather than preventing the whole app from starting.
            }
        }
    }

    void save() const {
        ofstream out(file_);
        for (const auto& person : people_) out << person->serialize() << '\n';
    }

    Person* find(const string& id) const {
        for (const auto& person : people_) if (person->id() == id) return person.get();
        return nullptr;
    }

    bool add(unique_ptr<Person> person) {
        if (find(person->id())) return false;
        people_.push_back(move(person));
        save();
        return true;
    }

    bool remove(const string& id) {
        auto it = find_if(people_.begin(), people_.end(), [&](const auto& p) { return p->id() == id; });
        if (it == people_.end()) return false;
        people_.erase(it);
        save();
        return true;
    }

    void list() const {
        if (people_.empty()) { cout << "No people have been registered yet.\n"; return; }
        for (const auto& person : people_) person->display(); // Runtime polymorphism
    }

    bool isStudentId(const string& id) const {
        Person* p = find(id);
        return p && p->isStudent();
    }

    bool isFacultyId(const string& id) const {
        Person* p = find(id);
        return p && p->role() == "Faculty";
    }

    int totalPeople() const { return static_cast<int>(people_.size()); }
    int countRole(const string& roleName) const {
        return static_cast<int>(count_if(people_.begin(), people_.end(), [&](const auto& p) { return p->role() == roleName; }));
    }
};

// ------------------------- Course and enrollment -------------------------

class Course {
private:
    string code_;
    string title_;
    int capacity_;
    string facultyId_;

public:
    Course(string code, string title, int capacity, string facultyId = "")
        : code_(cleanField(move(code))), title_(cleanField(move(title))), capacity_(capacity),
          facultyId_(cleanField(move(facultyId))) {
        if (capacity_ <= 0) throw invalid_argument("Course capacity must be greater than zero.");
    }

    const string& code() const { return code_; }
    const string& title() const { return title_; }
    int capacity() const { return capacity_; }
    const string& facultyId() const { return facultyId_; }

    bool operator==(const Course& other) const { return code_ == other.code_; }

    string serialize() const {
        return code_ + '|' + title_ + '|' + to_string(capacity_) + '|' + facultyId_;
    }

    friend ostream& operator<<(ostream& out, const Course& c) {
        out << left << setw(12) << c.code_ << " | " << setw(27) << c.title_
            << " | Capacity: " << setw(3) << c.capacity_ << " | Faculty ID: "
            << (c.facultyId_.empty() ? "Not assigned" : c.facultyId_);
        return out;
    }
};

struct Enrollment {
    string courseCode;
    string studentId;
    string status; // ENROLLED, WAITLIST, or DROPPED

    string serialize() const { return courseCode + '|' + studentId + '|' + status; }
};

class CourseManager {
private:
    vector<Course> courses_;
    vector<Enrollment> enrollments_;
    PersonManager& people_;
    const string courseFile_ = DATA_DIR + "/courses.txt";
    const string enrollmentFile_ = DATA_DIR + "/enrollments.txt";

    Course* findCourse(const string& code) {
        auto it = find_if(courses_.begin(), courses_.end(), [&](const Course& c) { return c.code() == code; });
        return it == courses_.end() ? nullptr : &*it;
    }
    const Course* findCourse(const string& code) const {
        auto it = find_if(courses_.begin(), courses_.end(), [&](const Course& c) { return c.code() == code; });
        return it == courses_.end() ? nullptr : &*it;
    }
    int activeCount(const string& code) const {
        return static_cast<int>(count_if(enrollments_.begin(), enrollments_.end(), [&](const Enrollment& e) {
            return e.courseCode == code && e.status == "ENROLLED";
        }));
    }
    void promoteWaitlisted(const string& code) {
        const Course* course = findCourse(code);
        if (!course || activeCount(code) >= course->capacity()) return;
        auto it = find_if(enrollments_.begin(), enrollments_.end(), [&](const Enrollment& e) {
            return e.courseCode == code && e.status == "WAITLIST";
        });
        if (it != enrollments_.end()) {
            it->status = "ENROLLED";
            cout << "A waiting-list student (" << it->studentId << ") has been promoted.\n";
        }
    }

public:
    explicit CourseManager(PersonManager& people) : people_(people) {}

    void load() {
        courses_.clear(); enrollments_.clear();
        { ifstream in(courseFile_); string line;
          while (getline(in, line)) { auto f = split(line); if (f.size() >= 4) {
              try { courses_.emplace_back(f[0], f[1], parseInt(f[2]), f[3]); } catch (...) {}
          }} }
        { ifstream in(enrollmentFile_); string line;
          while (getline(in, line)) { auto f = split(line); if (f.size() >= 3)
              enrollments_.push_back({f[0], f[1], f[2]}); } }
    }
    void save() const {
        ofstream outCourses(courseFile_); for (const auto& c : courses_) outCourses << c.serialize() << '\n';
        ofstream outEnrollments(enrollmentFile_); for (const auto& e : enrollments_) outEnrollments << e.serialize() << '\n';
    }

    bool addCourse(const Course& course) {
        if (findCourse(course.code())) return false;
        if (!course.facultyId().empty() && !people_.isFacultyId(course.facultyId()))
            throw invalid_argument("Faculty ID not found. Register the faculty member first or leave the field blank.");
        courses_.push_back(course); save(); return true;
    }

    void listCourses() const {
        if (courses_.empty()) { cout << "No courses have been created yet.\n"; return; }
        for (const auto& c : courses_) cout << c << " | Enrolled: " << activeCount(c.code())
                                                << " | Waiting: " << waitingCount(c.code()) << '\n';
    }

    int waitingCount(const string& code) const {
        return static_cast<int>(count_if(enrollments_.begin(), enrollments_.end(), [&](const Enrollment& e) {
            return e.courseCode == code && e.status == "WAITLIST";
        }));
    }

    bool enroll(const string& code, const string& studentId) {
        Course* course = findCourse(code);
        if (!course) throw invalid_argument("Course code not found.");
        if (!people_.isStudentId(studentId)) throw invalid_argument("Student ID not found (or the ID is not a student). ");
        auto existing = find_if(enrollments_.begin(), enrollments_.end(), [&](const Enrollment& e) {
            return e.courseCode == code && e.studentId == studentId && e.status != "DROPPED";
        });
        if (existing != enrollments_.end()) throw invalid_argument("This student is already enrolled or waiting for this course.");

        string status = activeCount(code) < course->capacity() ? "ENROLLED" : "WAITLIST";
        enrollments_.push_back({code, studentId, status});
        save();
        cout << (status == "ENROLLED" ? "Enrollment successful.\n" : "Course is full; student added to the waiting list.\n");
        return status == "ENROLLED";
    }

    bool drop(const string& code, const string& studentId) {
        auto it = find_if(enrollments_.begin(), enrollments_.end(), [&](const Enrollment& e) {
            return e.courseCode == code && e.studentId == studentId && e.status != "DROPPED";
        });
        if (it == enrollments_.end()) return false;
        bool freedSeat = it->status == "ENROLLED";
        it->status = "DROPPED";
        if (freedSeat) promoteWaitlisted(code);
        save(); return true;
    }

    void listEnrollments() const {
        if (enrollments_.empty()) { cout << "No enrollment records exist yet.\n"; return; }
        cout << left << setw(14) << "COURSE" << setw(16) << "STUDENT ID" << "STATUS\n";
        cout << string(47, '-') << '\n';
        for (const auto& e : enrollments_)
            cout << left << setw(14) << e.courseCode << setw(16) << e.studentId << e.status << '\n';
    }

    bool referencesPerson(const string& id) const {
        for (const auto& c : courses_) if (c.facultyId() == id) return true;
        return any_of(enrollments_.begin(), enrollments_.end(), [&](const Enrollment& e) {
            return e.studentId == id && e.status != "DROPPED";
        });
    }
    int courseCount() const { return static_cast<int>(courses_.size()); }
    int enrolledCount() const { return static_cast<int>(count_if(enrollments_.begin(), enrollments_.end(), [](const Enrollment& e) { return e.status == "ENROLLED"; })); }
    int waitingTotal() const { return static_cast<int>(count_if(enrollments_.begin(), enrollments_.end(), [](const Enrollment& e) { return e.status == "WAITLIST"; })); }
};

// ------------------------------- Library ---------------------------------

class LibraryItem {
private:
    string id_;
    string title_;
public:
    LibraryItem(string id, string title) : id_(cleanField(move(id))), title_(cleanField(move(title))) {}
    virtual ~LibraryItem() = default;
    const string& id() const { return id_; }
    const string& title() const { return title_; }
    virtual string type() const = 0;
    virtual string serialize() const = 0;
};

class Book : public LibraryItem {
private:
    string author_;
public:
    Book(string id, string title, string author) : LibraryItem(move(id), move(title)), author_(cleanField(move(author))) {}
    string type() const override { return "Book"; }
    string serialize() const override { return "Book|" + id() + '|' + title() + '|' + author_; }
    const string& author() const { return author_; }
};

class Journal : public LibraryItem {
private:
    string volume_;
public:
    Journal(string id, string title, string volume) : LibraryItem(move(id), move(title)), volume_(cleanField(move(volume))) {}
    string type() const override { return "Journal"; }
    string serialize() const override { return "Journal|" + id() + '|' + title() + '|' + volume_; }
    const string& volume() const { return volume_; }
};

struct IssueRecord {
    string itemId;
    string studentId;
    int issueDay = 0;   // Simulated campus day, not a calendar date.
    int returnDay = -1; // -1 means the item is still borrowed.
    string serialize() const { return itemId + '|' + studentId + '|' + to_string(issueDay) + '|' + to_string(returnDay); }
};

class LibraryManager {
private:
    vector<unique_ptr<LibraryItem>> items_;
    vector<IssueRecord> issues_;
    PersonManager& people_;
    const string catalogFile_ = DATA_DIR + "/library_catalog.txt";
    const string issueFile_ = DATA_DIR + "/library_issued.txt";

    LibraryItem* findItem(const string& id) {
        for (auto& item : items_) if (item->id() == id) return item.get();
        return nullptr;
    }
    const LibraryItem* findItem(const string& id) const {
        for (const auto& item : items_) if (item->id() == id) return item.get();
        return nullptr;
    }
    bool isBorrowed(const string& itemId) const {
        return any_of(issues_.begin(), issues_.end(), [&](const IssueRecord& r) { return r.itemId == itemId && r.returnDay == -1; });
    }

public:
    explicit LibraryManager(PersonManager& people) : people_(people) {}

    void load() {
        items_.clear(); issues_.clear();
        { ifstream in(catalogFile_); string line;
          while (getline(in, line)) { auto f = split(line); if (f.size() >= 4) {
              if (f[0] == "Book") items_.push_back(make_unique<Book>(f[1], f[2], f[3]));
              else if (f[0] == "Journal") items_.push_back(make_unique<Journal>(f[1], f[2], f[3]));
          }} }
        { ifstream in(issueFile_); string line;
          while (getline(in, line)) { auto f = split(line); if (f.size() >= 4)
              issues_.push_back({f[0], f[1], parseInt(f[2]), parseInt(f[3], -1)}); } }
    }
    void save() const {
        ofstream outCatalog(catalogFile_); for (const auto& item : items_) outCatalog << item->serialize() << '\n';
        ofstream outIssues(issueFile_); for (const auto& issue : issues_) outIssues << issue.serialize() << '\n';
    }

    bool addBook(const string& id, const string& title, const string& author) {
        if (findItem(id)) return false;
        items_.push_back(make_unique<Book>(id, title, author)); save(); return true;
    }
    bool addJournal(const string& id, const string& title, const string& volume) {
        if (findItem(id)) return false;
        items_.push_back(make_unique<Journal>(id, title, volume)); save(); return true;
    }

    void listItems() const {
        if (items_.empty()) { cout << "Library catalog is empty.\n"; return; }
        cout << left << setw(10) << "TYPE" << setw(14) << "ITEM ID" << setw(32) << "TITLE" << "STATUS\n";
        cout << string(70, '-') << '\n';
        for (const auto& item : items_) {
            cout << left << setw(10) << item->type() << setw(14) << item->id() << setw(32) << item->title()
                 << (isBorrowed(item->id()) ? "ISSUED" : "AVAILABLE") << '\n';
        }
    }

    void issueItem(const string& itemId, const string& studentId, int day) {
        if (!findItem(itemId)) throw invalid_argument("Library item ID not found.");
        if (!people_.isStudentId(studentId)) throw invalid_argument("Student ID not found (or the ID is not a student).");
        if (isBorrowed(itemId)) throw invalid_argument("This item is already issued.");
        if (day < 0) throw invalid_argument("Campus day cannot be negative.");
        issues_.push_back({itemId, studentId, day, -1});
        save(); cout << "Item issued successfully. Standard loan period: 14 simulated days.\n";
    }

    void returnItem(const string& itemId, int day) {
        auto it = find_if(issues_.begin(), issues_.end(), [&](const IssueRecord& r) { return r.itemId == itemId && r.returnDay == -1; });
        if (it == issues_.end()) throw invalid_argument("No active issue record was found for that item.");
        if (day < it->issueDay) throw invalid_argument("Return day cannot be earlier than issue day.");
        it->returnDay = day;
        int overdueDays = max(0, day - it->issueDay - 14);
        double fine = overdueDays * 5.0;
        save();
        cout << "Return recorded. Borrowed for " << day - it->issueDay << " simulated day(s).\n";
        cout << "Overdue fine: Rs. " << fixed << setprecision(2) << fine << '\n';
    }

    void listIssues() const {
        if (issues_.empty()) { cout << "No library issue history found.\n"; return; }
        cout << left << setw(14) << "ITEM ID" << setw(16) << "STUDENT ID" << setw(12) << "ISSUED DAY" << "RETURN DAY\n";
        cout << string(55, '-') << '\n';
        for (const auto& r : issues_) {
            cout << left << setw(14) << r.itemId << setw(16) << r.studentId << setw(12) << r.issueDay;
            if (r.returnDay == -1) cout << "Still issued\n"; else cout << r.returnDay << '\n';
        }
    }

    bool hasActiveLoanFor(const string& studentId) const {
        return any_of(issues_.begin(), issues_.end(), [&](const IssueRecord& r) { return r.studentId == studentId && r.returnDay == -1; });
    }
    int itemCount() const { return static_cast<int>(items_.size()); }
    int activeLoans() const { return static_cast<int>(count_if(issues_.begin(), issues_.end(), [](const IssueRecord& r) { return r.returnDay == -1; })); }
};

// -------------------------------- Finance --------------------------------

class FeeRecord {
private:
    string studentId_;
    double amountDue_;
    double amountPaid_;
    double fine_;

public:
    FeeRecord(string studentId, double amountDue, double amountPaid = 0.0, double fine = 0.0)
        : studentId_(cleanField(move(studentId))), amountDue_(amountDue), amountPaid_(amountPaid), fine_(fine) {
        if (amountDue_ < 0 || amountPaid_ < 0 || fine_ < 0 || amountPaid_ > amountDue_ + fine_)
            throw invalid_argument("Fee amounts are invalid.");
    }
    const string& studentId() const { return studentId_; }
    double due() const { return amountDue_; }
    double paid() const { return amountPaid_; }
    double fine() const { return fine_; }
    double outstanding() const { return max(0.0, amountDue_ + fine_ - amountPaid_); }
    void addFine(double value) {
        if (value < 0) throw invalid_argument("Fine cannot be negative.");
        fine_ += value;
    }
    FeeRecord& operator-=(double payment) {
        if (payment <= 0) throw invalid_argument("Payment must be greater than zero.");
        if (payment > outstanding() + 0.00001) throw invalid_argument("Payment exceeds the outstanding balance.");
        amountPaid_ += payment;
        return *this;
    }
    string serialize() const {
        ostringstream out;
        out << studentId_ << '|' << setprecision(12) << amountDue_ << '|' << amountPaid_ << '|' << fine_;
        return out.str();
    }
    friend ostream& operator<<(ostream& out, const FeeRecord& r) {
        out << "Student: " << r.studentId_ << " | Due: Rs. " << fixed << setprecision(2) << r.amountDue_
            << " | Paid: Rs. " << r.amountPaid_ << " | Fine: Rs. " << r.fine_
            << " | Outstanding: Rs. " << r.outstanding();
        return out;
    }
};

class Invoice {
private:
    static int counter_;
    string number_;
    string studentName_;
    double amountPaid_;
    double outstanding_;
public:
    Invoice(string studentName, double amountPaid, double outstanding)
        : number_("SCMS-INV-" + to_string(++counter_)), studentName_(cleanField(move(studentName))),
          amountPaid_(amountPaid), outstanding_(outstanding) {}
    friend ostream& operator<<(ostream& out, const Invoice& invoice) {
        out << "\n--------------- FEE INVOICE ---------------\n"
            << "Invoice No: " << invoice.number_ << '\n'
            << "Student: " << invoice.studentName_ << '\n'
            << "Amount paid in transaction: Rs. " << fixed << setprecision(2) << invoice.amountPaid_ << '\n'
            << "Remaining balance: Rs. " << invoice.outstanding_ << '\n'
            << "-------------------------------------------\n";
        return out;
    }
};
int Invoice::counter_ = 0;

class FinanceManager {
private:
    vector<FeeRecord> records_;
    const string file_ = DATA_DIR + "/fee_records.txt";
public:
    void load() {
        records_.clear(); ifstream in(file_); string line;
        while (getline(in, line)) {
            auto f = split(line);
            if (f.size() >= 4) {
                try { records_.emplace_back(f[0], parseDouble(f[1]), parseDouble(f[2]), parseDouble(f[3])); }
                catch (...) {}
            }
        }
    }
    void save() const { ofstream out(file_); for (const auto& r : records_) out << r.serialize() << '\n'; }
    FeeRecord* find(const string& studentId) {
        auto it = find_if(records_.begin(), records_.end(), [&](const FeeRecord& r) { return r.studentId() == studentId; });
        return it == records_.end() ? nullptr : &*it;
    }
    bool addRecord(const string& studentId, double due) {
        if (find(studentId)) return false;
        if (due < 0) throw invalid_argument("Fee due cannot be negative.");
        records_.emplace_back(studentId, due); save(); return true;
    }
    void recordPayment(const string& studentId, double amount, const PersonManager& people) {
        FeeRecord* record = find(studentId);
        if (!record) throw invalid_argument("No fee record exists for this student.");
        Person* person = people.find(studentId);
        if (!person) throw invalid_argument("Student record was not found.");
        *record -= amount; // Operator overloading: -= means record a payment.
        save();
        cout << Invoice(person->name(), amount, record->outstanding());
    }
    void addFine(const string& studentId, double amount) {
        FeeRecord* record = find(studentId);
        if (!record) throw invalid_argument("No fee record exists for this student.");
        record->addFine(amount); save();
    }
    void list() const {
        if (records_.empty()) { cout << "No fee records found.\n"; return; }
        for (const auto& r : records_) cout << r << '\n';
    }
    bool hasRecord(const string& studentId) const {
        return any_of(records_.begin(), records_.end(), [&](const FeeRecord& r) { return r.studentId() == studentId; });
    }
    int recordCount() const { return static_cast<int>(records_.size()); }
    double totalOutstanding() const { double s = 0; for (const auto& r : records_) s += r.outstanding(); return s; }
};

// --------------------------- Hostel / interfaces -------------------------

class CampusService {
public:
    virtual ~CampusService() = default;
    virtual string serviceName() const = 0;
};

class AccommodationService : public virtual CampusService {
public:
    virtual void printOccupancyReport() const = 0;
};

class ReportableService : public virtual CampusService {
public:
    virtual void saveReport() const = 0;
};

struct Room {
    string roomNo;
    string block;
    int capacity = 0;
    string serialize() const { return roomNo + '|' + block + '|' + to_string(capacity); }
};

struct RoomAllocation {
    string roomNo;
    string studentId;
    string serialize() const { return roomNo + '|' + studentId; }
};

class HostelManager : public AccommodationService, public ReportableService {
private:
    vector<Room> rooms_;
    vector<RoomAllocation> allocations_;
    PersonManager& people_;
    const string roomFile_ = DATA_DIR + "/hostel_rooms.txt";
    const string allocationFile_ = DATA_DIR + "/hostel_allocations.txt";

    Room* findRoom(const string& roomNo) {
        auto it = find_if(rooms_.begin(), rooms_.end(), [&](const Room& r) { return r.roomNo == roomNo; });
        return it == rooms_.end() ? nullptr : &*it;
    }
    int occupancy(const string& roomNo) const {
        return static_cast<int>(count_if(allocations_.begin(), allocations_.end(), [&](const RoomAllocation& a) { return a.roomNo == roomNo; }));
    }

public:
    explicit HostelManager(PersonManager& people) : people_(people) {}
    string serviceName() const override { return "Hostel Accommodation Service"; }

    void load() {
        rooms_.clear(); allocations_.clear();
        { ifstream in(roomFile_); string line; while (getline(in, line)) { auto f = split(line); if (f.size() >= 3 && parseInt(f[2]) > 0) rooms_.push_back({f[0], f[1], parseInt(f[2])}); } }
        { ifstream in(allocationFile_); string line; while (getline(in, line)) { auto f = split(line); if (f.size() >= 2) allocations_.push_back({f[0], f[1]}); } }
    }
    void save() const {
        ofstream roomOut(roomFile_); for (const auto& r : rooms_) roomOut << r.serialize() << '\n';
        ofstream allocationOut(allocationFile_); for (const auto& a : allocations_) allocationOut << a.serialize() << '\n';
    }

    bool addRoom(const string& roomNo, const string& block, int capacity) {
        if (findRoom(roomNo)) return false;
        if (capacity <= 0) throw invalid_argument("Room capacity must be at least one.");
        rooms_.push_back({cleanField(roomNo), cleanField(block), capacity}); save(); return true;
    }
    void listRooms() const {
        if (rooms_.empty()) { cout << "No hostel rooms have been created yet.\n"; return; }
        cout << left << setw(14) << "ROOM" << setw(18) << "BLOCK" << setw(12) << "OCCUPANCY" << "CAPACITY\n";
        cout << string(55, '-') << '\n';
        for (const auto& r : rooms_) cout << left << setw(14) << r.roomNo << setw(18) << r.block
            << setw(12) << (to_string(occupancy(r.roomNo)) + "/") << r.capacity << '\n';
    }
    void allocateRoom(const string& roomNo, const string& studentId) {
        Room* room = findRoom(roomNo);
        if (!room) throw invalid_argument("Room number not found.");
        if (!people_.isStudentId(studentId)) throw invalid_argument("Student ID not found (or the ID is not a student).");
        if (occupancy(roomNo) >= room->capacity) throw runtime_error("That room is already full.");
        auto existing = find_if(allocations_.begin(), allocations_.end(), [&](const RoomAllocation& a) { return a.studentId == studentId; });
        if (existing != allocations_.end()) throw invalid_argument("This student already has a hostel room.");
        allocations_.push_back({roomNo, studentId}); save(); cout << "Room allocated successfully.\n";
    }
    bool vacateRoom(const string& studentId) {
        auto it = find_if(allocations_.begin(), allocations_.end(), [&](const RoomAllocation& a) { return a.studentId == studentId; });
        if (it == allocations_.end()) return false;
        allocations_.erase(it); save(); return true;
    }
    void printOccupancyReport() const override {
        cout << "Hostel occupancy report\n";
        listRooms();
        cout << "Total rooms: " << rooms_.size() << " | Occupied beds: " << allocations_.size() << '\n';
    }
    void saveReport() const override {
        ofstream out(DATA_DIR + "/hostel_report.txt");
        out << serviceName() << "\n\n";
        for (const auto& r : rooms_) out << r.roomNo << " | Block " << r.block << " | Occupancy "
            << occupancy(r.roomNo) << '/' << r.capacity << '\n';
    }
    bool hasAllocation(const string& studentId) const {
        return any_of(allocations_.begin(), allocations_.end(), [&](const RoomAllocation& a) { return a.studentId == studentId; });
    }
    int roomCount() const { return static_cast<int>(rooms_.size()); }
    int allocationCount() const { return static_cast<int>(allocations_.size()); }
};

// ------------------------------ Campus reports ---------------------------

class Reports {
private:
    const PersonManager& people_;
    const CourseManager& courses_;
    const LibraryManager& library_;
    const FinanceManager& finance_;
    const HostelManager& hostel_;

public:
    Reports(const PersonManager& people, const CourseManager& courses, const LibraryManager& library,
            const FinanceManager& finance, const HostelManager& hostel)
        : people_(people), courses_(courses), library_(library), finance_(finance), hostel_(hostel) {}

    void printSummary(ostream& out) const {
        out << "SMART CAMPUS MANAGEMENT SYSTEM - CAMPUS SUMMARY\n";
        out << "================================================\n";
        out << "People registered: " << people_.totalPeople() << '\n';
        out << "  Students (including graduate students): " << people_.countRole("Student") + people_.countRole("Graduate Student") << '\n';
        out << "  Faculty: " << people_.countRole("Faculty") << '\n';
        out << "  Staff: " << people_.countRole("Staff") << '\n';
        out << "Courses created: " << courses_.courseCount() << '\n';
        out << "Active course enrollments: " << courses_.enrolledCount() << '\n';
        out << "Course waiting-list entries: " << courses_.waitingTotal() << '\n';
        out << "Library catalog items: " << library_.itemCount() << '\n';
        out << "Currently issued library items: " << library_.activeLoans() << '\n';
        out << "Fee records: " << finance_.recordCount() << '\n';
        out << "Outstanding fees: Rs. " << fixed << setprecision(2) << finance_.totalOutstanding() << '\n';
        out << "Hostel rooms: " << hostel_.roomCount() << '\n';
        out << "Hostel allocations: " << hostel_.allocationCount() << '\n';
    }

    void saveSummary() const {
        ofstream out(DATA_DIR + "/campus_report.txt");
        printSummary(out);
        cout << "Campus report saved to data/campus_report.txt\n";
    }
};

// ------------------------------- Application -----------------------------

class CampusSystem {
private:
    PersonManager people_;
    CourseManager courses_;
    LibraryManager library_;
    FinanceManager finance_;
    HostelManager hostel_;
    Reports reports_;

    void showErrorAction(const function<void()>& action) {
        try { action(); }
        catch (const exception& e) { cout << "Operation could not be completed: " << e.what() << '\n'; }
    }

    bool personHasDependencies(const string& id) const {
        return courses_.referencesPerson(id) || library_.hasActiveLoanFor(id) ||
               finance_.hasRecord(id) || hostel_.hasAllocation(id);
    }

    void addPerson() {
        heading("Register Person");
        cout << "1. Student\n2. Graduate student\n3. Faculty\n4. Staff\n";
        int type = readInt("Select person type: ");
        string id = readLine("ID / roll number: ");
        string name = readLine("Full name: ");
        string email = readLine("Email: ");
        unique_ptr<Person> person;
        if (type == 1 || type == 2) {
            string program = readLine("Program / degree: ");
            double gpa = readDouble("GPA (0 to 10): ");
            if (gpa < 0 || gpa > 10) { cout << "GPA must be between 0 and 10. Record not added.\n"; return; }
            if (type == 1) person = make_unique<Student>(id, name, email, program, gpa);
            else person = make_unique<GraduateStudent>(id, name, email, program, gpa, readLine("Research area: "));
        } else if (type == 3) {
            person = make_unique<Faculty>(id, name, email, readLine("Department: "));
        } else if (type == 4) {
            string dept = readLine("Department: ");
            person = make_unique<Staff>(id, name, email, dept, readLine("Job title: "));
        } else { cout << "Invalid person type.\n"; return; }

        if (people_.add(move(person))) cout << "Person registered and saved.\n";
        else cout << "That ID already exists. Use a unique ID.\n";
    }

    void searchPerson() const {
        string id = readLine("Enter ID to search: ");
        Person* person = people_.find(id);
        if (person) person->display(); else cout << "No person found with that ID.\n";
    }

    void personMenu() {
        while (true) {
            heading("Person Module");
            cout << "1. Register person\n2. List all people\n3. Search by ID\n4. Delete person\n0. Back to home\n";
            int choice = readInt("Choice: ");
            if (choice == 0) return;
            if (choice == 1) showErrorAction([&] { addPerson(); });
            else if (choice == 2) people_.list();
            else if (choice == 3) searchPerson();
            else if (choice == 4) {
                string id = readLine("Enter ID to delete: ");
                if (!people_.find(id)) cout << "No person found.\n";
                else if (personHasDependencies(id)) cout << "Cannot delete: this person is linked to course, fee, active library, or hostel records. Remove those links first.\n";
                else { people_.remove(id); cout << "Person record deleted.\n"; }
            } else cout << "Invalid choice.\n";
            pauseScreen();
        }
    }

    void courseMenu() {
        while (true) {
            heading("Course and Enrollment Module");
            cout << "1. Add course\n2. List courses\n3. Enroll student\n4. Drop course enrollment\n5. View enrollment records\n0. Back to home\n";
            int choice = readInt("Choice: ");
            if (choice == 0) return;
            if (choice == 1) showErrorAction([&] {
                string code = readLine("Course code: ");
                string title = readLine("Course title: ");
                int capacity = readInt("Seat capacity: ");
                string facultyId = readLine("Faculty ID (blank if not assigned): ", true);
                Course c(code, title, capacity, facultyId);
                if (courses_.addCourse(c)) cout << "Course added.\n"; else cout << "Course code already exists.\n";
            });
            else if (choice == 2) courses_.listCourses();
            else if (choice == 3) showErrorAction([&] {
                string code = readLine("Course code: ");
                string studentId = readLine("Student ID: ");
                courses_.enroll(code, studentId);
            });
            else if (choice == 4) {
                string code = readLine("Course code: ");
                string studentId = readLine("Student ID: ");
                bool ok = courses_.drop(code, studentId);
                cout << (ok ? "Enrollment dropped.\n" : "Matching active enrollment was not found.\n");
            }
            else if (choice == 5) courses_.listEnrollments();
            else cout << "Invalid choice.\n";
            pauseScreen();
        }
    }

    void libraryMenu() {
        while (true) {
            heading("Library Module");
            cout << "1. Add book\n2. Add journal\n3. View catalog\n4. Issue item\n5. Return item\n6. View issue history\n0. Back to home\n";
            int choice = readInt("Choice: ");
            if (choice == 0) return;
            if (choice == 1) showErrorAction([&] {
                string id = readLine("Book ID: "); string title = readLine("Book title: "); string author = readLine("Author: ");
                cout << (library_.addBook(id, title, author) ? "Book added.\n" : "Item ID already exists.\n");
            });
            else if (choice == 2) showErrorAction([&] {
                string id = readLine("Journal ID: "); string title = readLine("Journal title: "); string volume = readLine("Volume / issue: ");
                cout << (library_.addJournal(id, title, volume) ? "Journal added.\n" : "Item ID already exists.\n");
            });
            else if (choice == 3) library_.listItems();
            else if (choice == 4) showErrorAction([&] {
                string itemId = readLine("Item ID: ");
                string studentId = readLine("Student ID: ");
                int day = readInt("Campus day number (e.g. 1): ");
                library_.issueItem(itemId, studentId, day);
            });
            else if (choice == 5) showErrorAction([&] {
                string itemId = readLine("Item ID to return: ");
                int day = readInt("Current campus day number: ");
                library_.returnItem(itemId, day);
            });
            else if (choice == 6) library_.listIssues();
            else cout << "Invalid choice.\n";
            pauseScreen();
        }
    }

    void financeMenu() {
        while (true) {
            heading("Fee and Finance Module");
            cout << "1. Create fee record\n2. Record payment\n3. Add fine\n4. List fee records\n0. Back to home\n";
            int choice = readInt("Choice: ");
            if (choice == 0) return;
            if (choice == 1) showErrorAction([&] {
                string studentId = readLine("Student ID: ");
                Person* p = people_.find(studentId);
                if (!p || !p->isStudent()) throw invalid_argument("Register the student before creating a fee record.");
                double due = readDouble("Amount due (Rs.): ");
                cout << (finance_.addRecord(studentId, due) ? "Fee record created.\n" : "A fee record already exists for this student.\n");
            });
            else if (choice == 2) showErrorAction([&] {
                string studentId = readLine("Student ID: ");
                double amount = readDouble("Payment amount (Rs.): ");
                finance_.recordPayment(studentId, amount, people_);
            });
            else if (choice == 3) showErrorAction([&] {
                string studentId = readLine("Student ID: ");
                double amount = readDouble("Fine amount (Rs.): ");
                finance_.addFine(studentId, amount);
                cout << "Fine added.\n";
            });
            else if (choice == 4) finance_.list();
            else cout << "Invalid choice.\n";
            pauseScreen();
        }
    }

    void hostelMenu() {
        while (true) {
            heading("Hostel Module - " + hostel_.serviceName());
            cout << "1. Add room\n2. List rooms and occupancy\n3. Allocate room to student\n4. Vacate room\n5. Save hostel occupancy report\n0. Back to home\n";
            int choice = readInt("Choice: ");
            if (choice == 0) return;
            if (choice == 1) showErrorAction([&] {
                string roomNo = readLine("Room number: "); string block = readLine("Hostel block: "); int capacity = readInt("Room capacity: ");
                cout << (hostel_.addRoom(roomNo, block, capacity) ? "Room added.\n" : "Room number already exists.\n");
            });
            else if (choice == 2) hostel_.printOccupancyReport();
            else if (choice == 3) showErrorAction([&] {
                string roomNo = readLine("Room number: ");
                string studentId = readLine("Student ID: ");
                hostel_.allocateRoom(roomNo, studentId);
            });
            else if (choice == 4) {
                cout << (hostel_.vacateRoom(readLine("Student ID to vacate: ")) ? "Room vacated.\n" : "No room allocation found for that student.\n");
            }
            else if (choice == 5) { hostel_.saveReport(); cout << "Report saved to data/hostel_report.txt\n"; }
            else cout << "Invalid choice.\n";
            pauseScreen();
        }
    }

    void reportsMenu() {
        while (true) {
            heading("Reports Module");
            cout << "1. Display campus summary\n2. Save campus summary to file\n3. Display hostel occupancy report\n0. Back to home\n";
            int choice = readInt("Choice: ");
            if (choice == 0) return;
            if (choice == 1) reports_.printSummary(cout);
            else if (choice == 2) reports_.saveSummary();
            else if (choice == 3) hostel_.printOccupancyReport();
            else cout << "Invalid choice.\n";
            pauseScreen();
        }
    }

public:
    CampusSystem() : courses_(people_), library_(people_), hostel_(people_),
                     reports_(people_, courses_, library_, finance_, hostel_) {
        fs::create_directories(DATA_DIR);
        people_.load();
        courses_.load();
        library_.load();
        finance_.load();
        hostel_.load();
    }

    void run() {
        while (true) {
            heading("SMART CAMPUS MANAGEMENT SYSTEM (SCMS)");
            cout << "1. Person management\n2. Course and enrollment\n3. Library\n"
                 << "4. Fee and finance\n5. Hostel\n6. Reports\n0. Save and exit\n";
            int choice = readInt("Select a module: ");
            if (choice == 0) {
                // Each successful operation saves to its relevant file; save again on exit as a safeguard.
                people_.save(); courses_.save(); library_.save(); finance_.save(); hostel_.save();
                cout << "All modules saved. Thank you for using SCMS.\n";
                return;
            }
            if (choice == 1) personMenu();
            else if (choice == 2) courseMenu();
            else if (choice == 3) libraryMenu();
            else if (choice == 4) financeMenu();
            else if (choice == 5) hostelMenu();
            else if (choice == 6) reportsMenu();
            else cout << "Invalid choice. Please select one of the listed options.\n";
        }
    }
};

int main() {
    try {
        CampusSystem app;
        app.run();
    } catch (const exception& e) {
        cerr << "Fatal application error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
