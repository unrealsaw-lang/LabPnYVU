#include "FileManager.h"
#include "EmptyFileException.h"
#include "InvalidFileDataException.h"
#include "InvalidDataException.h"
#include "InvalidOperationException.h"
#include "CourseLimitViolationException.h"
#include "MissingObjectException.h"
#include <stdexcept>

static const char* dataDirectory = "data/";
static const char* journalFile = "data/journal.log";
static const char* reportFile = "data/report.txt";
static const char* coursesFile= "data/courses.txt";
static const char* studentsFile = "data/students.txt";
static const char* adminsFile = "data/admins.txt";
static const char* professorsFile = "data/professors.txt";

static int parseFile(const std::string& str, const std::string& fileName) {
    try {
        size_t pos = 0;
        int val = std::stoi(str, &pos);
        if (str.empty() || pos != str.size()) throw InvalidFileDataException("Bad number: " + str + " (" + fileName + ")");
        return val;
    }
    catch (const InvalidFileDataException&) {
        throw;
    }
    catch (...) {
        throw InvalidFileDataException("Bad number: " + str + " (" + fileName + ")");
    }
}

static void validateData(int id, const std::string& idStr, const std::string& field1, const std::string& field2, const std::string& name) {
    if (id <= 0) {
        throw InvalidDataException("Bad " + name + " id: " + idStr);
    }
    if (field1.empty() || field2.empty()) {
        throw InvalidFileDataException("Empty fields for " + name + " with id " + idStr);
    }
}

static Student* findStudentById(const std::vector<Student*>& allStuds, int id) {
    for (Student* S : allStuds) {
        if (S && S->getId() == id) return S;
    }
    throw MissingObjectException("Student with id " + std::to_string(id) + " not found");
}
static Professor* findProfessorById(const std::vector<Professor*>& allProfs, int id) {
    for (Professor* P : allProfs) {
        if (P && P->getId() == id) return P;
    }
    throw MissingObjectException("Professor with id " + std::to_string(id) + " not found");
}

static std::vector<Student*> loadStudentsData() {
    std::ifstream file(studentsFile);
    if (!file.is_open()) throw FileException("Cannot open students file");

    std::vector<Student*> result;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string idStr, name, num, marks;
        if (!std::getline(ss, idStr, '|') || !std::getline(ss, name, '|') || !std::getline(ss, num, '|')) {
            throw InvalidFileDataException("Bad student line: " + line);
        }
        std::getline(ss, marks);

        int id = parseFile(idStr, "students file");
        validateData(id, idStr, name, num, "student");

        Student* S = new Student(id, name, num);
        if (!marks.empty()) {
            std::stringstream ms(marks);
            std::string M;
            while (std::getline(ms, M, ',')) {
                if (M.empty()) throw InvalidFileDataException("Empty mark in student id " + idStr);
                S->addMark(parseFile(M, "students file"));
            }
        }
        result.push_back(S);
    }
    return result;
}
static std::vector<Professor*> loadProfessorsData() {
    std::ifstream file(professorsFile);
    if (!file.is_open()) throw FileException("Cannot open professors file");

    std::vector<Professor*> result;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string idStr, name, dep, feedbacks;
        if (!std::getline(ss, idStr, '|') || !std::getline(ss, name, '|') || !std::getline(ss, dep, '|')) {
            throw InvalidFileDataException("Bad professor line: " + line);
        }
        std::getline(ss, feedbacks);

        int id = parseFile(idStr, "professors file");
        validateData(id, idStr, name, dep, "professor");

        Professor* P = new Professor(id, name, dep);
        if (!feedbacks.empty()) {
            std::stringstream fs(feedbacks);
            std::string F;
            while (std::getline(fs, F, ',')) {
                if (F.empty()) throw InvalidFileDataException("Empty feedback in professor id " + idStr);
                P->rate(parseFile(F, "professors file"));
            }
        }
        result.push_back(P);
    }
    return result;
}
static std::vector<Admin*> loadAdminsData() {
    std::ifstream file(adminsFile);
    if (!file.is_open()) throw FileException("Cannot open admins file");

    std::vector<Admin*> result;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string idStr, name, resp;
        if (!std::getline(ss, idStr, '|') || !std::getline(ss, name, '|') || !std::getline(ss, resp)) {
            throw InvalidFileDataException("Bad admin line: " + line);
        }

        int id = parseFile(idStr, "admins file");
        validateData(id, idStr, name, resp, "admin");

        result.push_back(new Admin(id, name, resp));
    }
    return result;
}

static void attachProfessorsToCourse(Course* C, const std::string& profSeg, const std::vector<Professor*>& allProfs, const std::string& fileName) {
    if (profSeg.rfind("professors:", 0) != 0) throw InvalidFileDataException("Expected 'professors:' in " + fileName);

    std::string idsPart = profSeg.substr(11);
    if (idsPart.empty()) throw InvalidFileDataException("Course has no professors in " + fileName);

    std::stringstream pts(idsPart);
    std::string pId;
    while (std::getline(pts, pId, ',')) {
        if (pId.empty()) throw InvalidFileDataException("Empty professor id in " + fileName);
        int targetId = parseFile(pId, fileName);
        Professor* found = findProfessorById(allProfs, targetId);
        if (C->getProfessors().find(found) == -1) { *C += found; }
    }
}
static void attachStudentsToCourse(Course* C, const std::string& studSeg, const std::vector<Student*>& allStuds) {
    if (studSeg.rfind("students:", 0) != 0) throw InvalidFileDataException("Expected 'students:' in course line");

    std::string idsPart = studSeg.substr(9);
    if (idsPart.empty()) return;

    std::stringstream sts(idsPart);
    std::string sId;
    while (std::getline(sts, sId, ',')) {
        if (sId.empty()) throw InvalidFileDataException("Empty student id in course");
        int targetId = parseFile(sId, "students file");
        Student* found = findStudentById(allStuds, targetId);
        *C += found;
    }
}

static std::vector<Course*> loadCoursesData(const std::vector<Professor*>& allProfs, const std::vector<Student*>& allStuds) {
    std::ifstream file(coursesFile);
    if (!file.is_open()) throw FileException("Cannot open courses file");

    std::vector<Course*> result;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string idStr, lang, lvl, sched, maxStr, profSeg, studSeg;
        if (!std::getline(ss, idStr, '|') || !std::getline(ss, lang, '|') || !std::getline(ss, lvl, '|') || !std::getline(ss, sched, '|') || !std::getline(ss, maxStr, '|') ||  !std::getline(ss, profSeg, '|') || !std::getline(ss, studSeg)) {
            throw InvalidFileDataException("Bad course line: " + line);
        }

        int courseId = parseFile(idStr, "courses file");
        int maxCount = parseFile(maxStr, "courses file");
        if (courseId <= 0) throw InvalidDataException("Bad course id: " + idStr);
        if (maxCount <= 0) throw InvalidDataException("Bad course capacity: " + maxStr);
        if (lang.empty() || lvl.empty() || sched.empty()) {
            throw InvalidFileDataException("Empty fields in course line: " + line);
        }
        if (profSeg.rfind("professors:", 0) != 0) {
            throw InvalidFileDataException("Expected 'professors:' in course line");
        }

        std::string profIdsPart = profSeg.substr(11);
        size_t commaPos = profIdsPart.find(',');
        std::string firstProfStr;
        if (commaPos == std::string::npos) {
            firstProfStr = profIdsPart;
        }
        else {
            firstProfStr = profIdsPart.substr(0, commaPos);
        }
        int mainProfId = parseFile(firstProfStr, "courses file");
        Professor* mainProf = findProfessorById(allProfs, mainProfId);

        Course* C = new Course(courseId, lang, lvl, mainProf, sched, maxCount);
        result.push_back(C);
        attachProfessorsToCourse(C, profSeg, allProfs, "courses file");
        attachStudentsToCourse(C, studSeg, allStuds);
    }
    return result;
}

void FileManager::writeLog(const std::string& message) {
    std::ofstream logFile(journalFile, std::ios::app);
    if (!logFile.is_open()) throw FileException("Cannot open journal file");

    time_t seconds = time(nullptr);
    tm timeInfo{};
    localtime_s(&timeInfo, &seconds);

    char timeBuffer[20];
    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", &timeInfo);

    logFile << "[" << timeBuffer << "] " << message << "\n";
}

void FileManager::saveState(const collection<Course*>& allCourses, const collection<Student*>& allStuds, const collection<Professor*>& allProfs, const collection<Admin*>& allAdmins) {
    std::ofstream studFile(studentsFile);
    if (!studFile.is_open()) throw FileException("Cannot open students file");

    for (int i = 0; i < allStuds.getSize(); i++) {
        Student* S = allStuds.get(i);
        studFile << S->getId() << "|" << S->getName() << "|" << S->getStudentId() << "|";
        const auto& marks = S->getMarks();
        for (size_t j = 0; j < marks.size(); j++) {
            studFile << marks[j];
            if (j + 1 < marks.size()) studFile << ",";
        }
        studFile << "\n";
    }

    std::ofstream profFile(professorsFile);
    if (!profFile.is_open()) throw FileException("Cannot open professors file");

    for (int i = 0; i < allProfs.getSize(); i++) {
        Professor* P = allProfs.get(i);
        profFile << P->getId() << "|" << P->getName() << "|" << P->getDepartment() << "|";
        const auto& feedbacks = P->getFeedbacks();
        for (size_t j = 0; j < feedbacks.size(); j++) {
            profFile << feedbacks[j];
            if (j + 1 < feedbacks.size()) profFile << ",";
        }
        profFile << "\n";
    }

    std::ofstream admFile(adminsFile);
    if (!admFile.is_open()) throw FileException("Cannot open admins file");

    for (int i = 0; i < allAdmins.getSize(); i++) {
        Admin* A = allAdmins.get(i);
        admFile << A->getId() << "|" << A->getName() << "|" << A->getResponsibility() << "\n";
    }

    std::ofstream courseFile(coursesFile);
    if (!courseFile.is_open()) throw FileException("Cannot open courses file");

    for (int i = 0; i < allCourses.getSize(); i++) {
        Course* C = allCourses.get(i);
        courseFile << C->getId() << "|" << C->getLanguage() << "|"
            << C->getLevel() << "|" << C->getSchedule() << "|"
            << C->getMaxCount() << "|professors:";

        const auto& profs = C->getProfessors();
        for (int j = 0; j < profs.getSize(); j++) {
            courseFile << profs.get(j)->getId();
            if (j + 1 < profs.getSize()) courseFile << ",";
        }

        courseFile << "|students:";
        const auto& studs = C->getStudents();
        for (int j = 0; j < studs.getSize(); j++) {
            courseFile << studs.get(j)->getId();
            if (j + 1 < studs.getSize()) courseFile << ",";
        }
        courseFile << "\n";
    }

    writeLog("State saved");
}

void FileManager::loadState(collection<Course*>& allCourses, collection<Student*>& allStuds, collection<Professor*>& allProfs, collection<Admin*>& allAdmins) {
    std::vector<Student*> tempStuds;
    std::vector<Professor*> tempProfs;
    std::vector<Admin*> tempAdmins;
    std::vector<Course*> tempCourses;

    try {
        tempStuds = loadStudentsData();
        tempProfs = loadProfessorsData();
        tempAdmins = loadAdminsData();
        tempCourses = loadCoursesData(tempProfs, tempStuds);

        for (auto* C : allCourses) delete C;
        for (auto* P : allProfs) delete P;
        for (auto* S : allStuds) delete S;
        for (auto* A : allAdmins) delete A;

        allCourses.clear();
        allStuds.clear();
        allProfs.clear();
        allAdmins.clear();

        for (auto* S : tempStuds) allStuds.add(S);
        for (auto* P : tempProfs) allProfs.add(P);
        for (auto* A : tempAdmins) allAdmins.add(A);
        for (auto* C : tempCourses) allCourses.add(C);

        writeLog("State loaded");
    }
    catch (const LanguageSchoolException&) {
        for (auto* C : tempCourses) delete C;
        for (auto* A : tempAdmins) delete A;
        for (auto* P : tempProfs) delete P;
        for (auto* S : tempStuds) delete S;
        throw;
    }
    catch (...) {
        for (auto* C : allCourses) delete C;
        for (auto* A : allAdmins) delete A;
        for (auto* P : allProfs) delete P;
        for (auto* S : allStuds) delete S;
        throw FileException("Wrong format or broken data");
    }
}

void FileManager::generateReport(const collection<Course*>& allCourses, const collection<Student*>& allStuds, const collection<Professor*>& allProfs, const collection<Admin*>& allAdmins) {
    std::ofstream systemReportFile(reportFile);
    if (!systemReportFile.is_open()) throw FileException("Cannot create report file");

    systemReportFile << "                                                                    Language school report\n";

    systemReportFile << "\nCourse info:\n";
    systemReportFile << "Total courses: " << allCourses.getSize() << "\n";

    for (int i = 0; i < allCourses.getSize(); i++) {
        Course* currentCourse = allCourses.get(i);
        systemReportFile << i + 1 << ") id: " << currentCourse->getId()
            << ", language: " << currentCourse->getLanguage()
            << ", level: " << currentCourse->getLevel()
            << ", capacity: " << currentCourse->getStudentCount() << "/" << currentCourse->getMaxCount()
            << ", schedule: " << currentCourse->getSchedule() << "\n   professor(s): ";

        const auto& courseProfs = currentCourse->getProfessors();
        if (courseProfs.getSize() == 0) systemReportFile << "none";
        else {
            int profIndex = 0;
            for (auto profPtr : courseProfs) {
                systemReportFile << profPtr->getName();
                profIndex++;
                if (profIndex < courseProfs.getSize()) systemReportFile << ", ";
            }
        }

        systemReportFile << "\n   student(s): ";
        const auto& courseStuds = currentCourse->getStudents();
        if (courseStuds.getSize() == 0) systemReportFile << "none";
        else {
            int studIndex = 0;
            for (auto studPtr : courseStuds) {
                systemReportFile << studPtr->getName();
                studIndex++;
                if (studIndex < courseStuds.getSize()) systemReportFile << ", ";
            }
        }
        systemReportFile << "\n";
    }

    systemReportFile << "\nStudent info:\n";
    systemReportFile << "Total students: " << allStuds.getSize() << "\n";

    for (int i = 0; i < allStuds.getSize(); i++) {
        Student* currentStud = allStuds.get(i);
        systemReportFile << i + 1 << ") id: " << currentStud->getId()
            << ", name: " << currentStud->getName()
            << ", student number: " << currentStud->getStudentId() << "\n   mark(s): ";

        const auto& studentMarks = currentStud->getMarks();
        if (studentMarks.empty()) systemReportFile << "no marks";
        else {
            for (size_t j = 0; j < studentMarks.size(); j++) {
                systemReportFile << studentMarks[j];
                if (j + 1 < studentMarks.size()) systemReportFile << ", ";
            }
        }
        systemReportFile << "\n";
    }

    systemReportFile << "\nProfessor info:\n";
    systemReportFile << "Total professors: " << allProfs.getSize() << "\n";

    for (int i = 0; i < allProfs.getSize(); i++) {
        Professor* currentProf = allProfs.get(i);
        systemReportFile << i + 1 << ") id: " << currentProf->getId()
            << ", name: " << currentProf->getName()
            << ", department: " << currentProf->getDepartment() << "\n   feedback(s): ";

        const auto& profFeedbacks = currentProf->getFeedbacks();
        if (profFeedbacks.empty()) {
            systemReportFile << "no feedbacks";
        }
        else {
            for (size_t j = 0; j < profFeedbacks.size(); j++) {
                systemReportFile << profFeedbacks[j];
                if (j + 1 < profFeedbacks.size()) systemReportFile << ", ";
            }
        }
        systemReportFile << "\n";
    }

    systemReportFile << "\nAdmin info:\n";
    systemReportFile << "Total admins: " << allAdmins.getSize() << "\n";

    for (int i = 0; i < allAdmins.getSize(); i++) {
        Admin* currentAdmin = allAdmins.get(i);
        systemReportFile << i + 1 << ") id: " << currentAdmin->getId()
            << ", name: " << currentAdmin->getName()
            << ", responsibility: " << currentAdmin->getResponsibility() << "\n";
    }

    systemReportFile << "\n";
    systemReportFile.close();

    writeLog("Report created");
}