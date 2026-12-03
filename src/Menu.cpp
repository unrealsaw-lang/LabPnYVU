#include "Menu.h"
#include "Course.h"
#include "Professor.h"
#include "Student.h"
#include "Admin.h"
#include "FileManager.h"
#include "AnalyticsManager.h"
#include "UniqueIdDuplicationException.h"
#include "InvalidDataException.h"
#include "InvalidOperationException.h"
#include <iostream>
#include <memory>
#include <fstream>
#include <ctime>


template <typename T> static void addToCollection(std::unique_ptr<T> obj, collection<T*>& col) {
    if (!obj) throw MissingObjectException("Pointer to null");

    for (const auto& existing : col) {
        if (existing != nullptr && existing->getId() == obj->getId())
            throw UniqueIdDuplicationException("ID: " + std::to_string(obj->getId()) + " is already taken");
    }

    col.add(obj.release());
    std::cout << "\nSuccess!\n";
}
template <typename T> static void removeFromCollection(T* obj, collection<T*>& col) {
    if (obj) {
        col.remove(obj);
        std::cout << "\nSuccess!\n";
    }
}
template <typename T> static void getCollectionSize(const collection<T*>& col) {
    if (col.getSize() != 0) std::cout << "\nSize of the collection: " << col.getSize();
    else std::cout << "\nCollection is empty...";
}
template <typename T> static int promptUniqueId(const collection<T*>& col, const std::string& prompt) {
    while (true) {
        int id = promptInt(prompt);
        bool isDuplicate = false;
        for (const auto& obj : col) {
            if (obj != nullptr && obj->getId() == id) {
                isDuplicate = true;
                break;
            }
        }
        if (!isDuplicate) return id;
        std::cout << "ID: " << id << " already taken!\n";
    }
}

std::string promptName(const std::string& prompt) {
    std::cout << prompt;
    std::string n;
    std::getline(std::cin, n);
    return n;
}
int promptInt(const std::string& prompt) {
    std::cout << prompt;
    int v;

    while (!(std::cin >> v)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Input error!\n";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return v;
}

void initTestData(collection<Professor*>& allProfs, collection<Student*>& allStuds, collection<Course*>& allCourses, collection<Admin*>& allAdmins) {
    auto P1 = std::make_unique<Professor>(1, "Andrew", "Foreign");
    auto rawP1 = P1.get();
    allProfs.add(P1.release());

    auto P2 = std::make_unique<Professor>(2, "Bob", "Native");
    auto rawP2 = P2.get();
    allProfs.add(P2.release());

    auto P3 = std::make_unique<Professor>(3, "Nastya", "Foreign");
    auto rawP3 = P3.get();
    allProfs.add(P3.release());

    auto P4 = std::make_unique<Professor>(4, "Diana", "Native");
    auto rawP4 = P4.get();
    allProfs.add(P4.release());

    auto P5 = std::make_unique<Professor>(5, "Edward", "Linguistics");
    auto rawP5 = P5.get();
    allProfs.add(P5.release());

    auto P6 = std::make_unique<Professor>(6, "Fiona", "Linguistics");
    auto rawP6 = P6.get();
    allProfs.add(P6.release());

    auto C1 = std::make_unique<Course>(1, "English", "A1", rawP1, "Mon 12:00", 6);
    auto rawC1 = C1.get();
    allCourses.add(C1.release());

    auto C2 = std::make_unique<Course>(2, "English", "A1", rawP3, "Mon 12:00", 8);
    auto rawC2 = C2.get();
    allCourses.add(C2.release());

    auto C3 = std::make_unique<Course>(3, "English", "B2", rawP1, "Tue 10:00", 10);
    auto rawC3 = C3.get();
    allCourses.add(C3.release());

    auto C4 = std::make_unique<Course>(4, "English", "B2", rawP3, "Tue 10:00", 10);
    auto rawC4 = C4.get();
    allCourses.add(C4.release());

    auto C5 = std::make_unique<Course>(5, "Russian", "B2", rawP2, "Mon 10:00", 12);
    auto rawC5 = C5.get();
    allCourses.add(C5.release());

    auto C6 = std::make_unique<Course>(6, "Russian", "A1", rawP4, "Wed 14:00", 10);
    auto rawC6 = C6.get();
    allCourses.add(C6.release());

    auto C7 = std::make_unique<Course>(7, "German", "A1", rawP5, "Wed 14:00", 8);
    auto rawC7 = C7.get();
    allCourses.add(C7.release());

    auto C8 = std::make_unique<Course>(8, "German", "B2", rawP6, "Thu 16:00", 8);
    auto rawC8 = C8.get();
    allCourses.add(C8.release());

    auto S1 = std::make_unique<Student>(1, "Steve", "50128");
    auto rawS1 = S1.get();
    allStuds.add(S1.release());

    auto S2 = std::make_unique<Student>(2, "Bob", "44101");
    auto rawS2 = S2.get();
    allStuds.add(S2.release());

    auto S3 = std::make_unique<Student>(3, "Alex", "15223");
    auto rawS3 = S3.get();
    allStuds.add(S3.release());

    auto S4 = std::make_unique<Student>(4, "Andrew", "73077");
    auto rawS4 = S4.get();
    allStuds.add(S4.release());

    auto S5 = std::make_unique<Student>(5, "David", "22401");
    auto rawS5 = S5.get();
    allStuds.add(S5.release());

    auto S6 = std::make_unique<Student>(6, "George", "55940");
    auto rawS6 = S6.get();
    allStuds.add(S6.release());

    auto S7 = std::make_unique<Student>(7, "Helen", "61002");
    auto rawS7 = S7.get();
    allStuds.add(S7.release());

    auto S8 = std::make_unique<Student>(8, "Ivan", "77319");
    auto rawS8 = S8.get();
    allStuds.add(S8.release());

    auto S9 = std::make_unique<Student>(9, "Kate", "88412");
    allStuds.add(S9.release());

    auto S10 = std::make_unique<Student>(10, "Liam", "99504");
    allStuds.add(S10.release());

    auto A1 = std::make_unique<Admin>(101, "Ann", "Admissions");
    auto rawA1 = A1.get();
    allAdmins.add(A1.release());

    auto A2 = std::make_unique<Admin>(102, "Beth", "Admissions");
    auto rawA2 = A2.get();
    allAdmins.add(A2.release());

    auto A3 = std::make_unique<Admin>(103, "Carl", "Scheduling");
    auto rawA3 = A3.get();
    allAdmins.add(A3.release());

    auto A4 = std::make_unique<Admin>(104, "Dana", "Scheduling");
    auto rawA4 = A4.get();
    allAdmins.add(A4.release());

    *rawC1 += rawS1;
    *rawC1 += rawS2;
    *rawC1 += rawS3;
    *rawC1 += rawS4;
    *rawC1 += rawS5;
    *rawC1 += rawS6;

    *rawC2 += rawS1;
    *rawC2 += rawS7;

    *rawC3 += rawS2;
    *rawC3 += rawS3;

    *rawC5 += rawS1;
    *rawC5 += rawS8;

    *rawC7 += rawS4;
    *rawC7 += rawS5;

    *rawA1 += rawC1;
    *rawA1 += rawC2;

    *rawA2 += rawC3;
    *rawA2 += rawC4;

    *rawA3 += rawC5;

    *rawA4 += rawC6;

    rawS1->addMark(9);
    rawS1->addMark(10);

    rawS2->addMark(8);
    rawS2->addMark(9);

    rawS3->addMark(7);
    rawS3->addMark(8);

    rawS4->addMark(6);
    rawS4->addMark(7);

    rawS5->addMark(9);
    rawS6->addMark(10);
    rawS7->addMark(8);
    rawS8->addMark(6);

    rawP1->rate(5);
    rawP1->rate(5);

    rawP2->rate(4);
    rawP2->rate(5);

    rawP3->rate(5);
    rawP4->rate(4);
    rawP5->rate(3);
    rawP5->rate(4);
}

static Course* findCourse(const collection<Course*>& allCourses) {
    while (true) {
        std::cout << "\n1. By id\n2. By language\n3. By level\n4. By schedule\n5. By student count\n6. By professor count\n7. By max count\n0. Back\n";
        int c = promptInt("Your choice: ");
        if (c == 0) return nullptr;
        try {
            if (c == 1) { 
                int id = promptInt("Enter id: "); 
                return allCourses.findBy([id](const Course* crs) { return crs->getId() == id; }); 
            }
            else if (c == 2) { 
                std::string sId = promptName("Enter language: "); 
                return allCourses.findBy([sId](const Course* crs) { return crs->getLanguage() == sId; }); 
            }
            else if (c == 3) { 
                std::string lvl = promptName("Enter level: "); 
                return allCourses.findBy([lvl](const Course* crs) { return crs->getLevel() == lvl; }); 
            }
            else if (c == 4) { 
                std::string sched = promptName("Enter schedule: "); 
                return allCourses.findBy([sched](const Course* crs) { return crs->getSchedule() == sched; }); 
            }
            else if (c == 5) { 
                int n = promptInt("Enter student count: "); 
                return allCourses.findBy([n](const Course* crs) { return crs->getStudentCount() == n; }); 
            }
            else if (c == 6) { 
                int n = promptInt("Enter professor count: "); 
                return allCourses.findBy([n](const Course* crs) { return crs->getProfessorCount() == n; }); 
            }
            else if (c == 7) { 
                int max = promptInt("Enter max count: "); 
                return allCourses.findBy([max](const Course* crs) { return crs->getMaxCount() == max; }); 
            }
        }
        catch (const MissingObjectException& E) { std::cout << "\n[Not found] " << E.what() << ". Try again\n"; FileManager::writeLog(E.what()); }
        catch (const LanguageSchoolException& E) { std::cout << "\n[Search error] " << E.what() << ". Try again\n"; FileManager::writeLog(E.what()); }
    }
}
static Student* findStudent(const collection<Student*>& allStuds) {
    while (true) {
        std::cout << "\n1. By id\n2. By student id\n3. By name\n4. By course count\n5. By average grade\n0. Back\n";
        int c = promptInt("Your choice: ");
        if (c == 0) return nullptr;
        try {
            if (c == 1) { 
                int id = promptInt("Enter id: "); 
                return allStuds.findBy([id](const Student* stud) { return stud->getId() == id; }); 
            }
            else if (c == 2) { 
                std::string sId = promptName("Enter student id: "); 
                return allStuds.findBy([sId](const Student* stud) { return stud->getStudentId() == sId; }); 
            }
            else if (c == 3) { 
                std::string name = promptName("Enter name: "); 
                return allStuds.findBy([name](const Student* stud) { return stud->getName() == name; }); 
            }
            else if (c == 4) { 
                int n = promptInt("Enter course count: "); 
                return allStuds.findBy([n](const Student* stud) { return stud->getCount() == n; }); 
            }
            else if (c == 5) { 
                double avg = promptInt("Enter min average: "); 
                return allStuds.findBy([avg](const Student* stud) { return stud->calculateAverageMark() > avg; }); 
            }
        }
        catch (const MissingObjectException& E) { std::cout << "\n[Not found] " << E.what() << ". Try again\n";  FileManager::writeLog(E.what()); }
        catch (const LanguageSchoolException& E) { std::cout << "\n[Search error] " << E.what() << ". Try again\n"; FileManager::writeLog(E.what()); }
    }
}
static Professor* findProfessor(const collection<Professor*>& allProfs) {
    while (true) {
        std::cout << "\n1. By id\n2. By department\n3. By name\n4. By course count\n5. By average rating\n0. Back\n";
        int c = promptInt("Your choice: ");
        if (c == 0) return nullptr;
        try {
            if (c == 1) { 
                int id = promptInt("Enter id: "); 
                return allProfs.findBy([id](const Professor* prof) { return prof->getId() == id; }); 
            }
            else if (c == 2) { 
                std::string dep = promptName("Enter department: "); 
                return allProfs.findBy([dep](const Professor* prof) { return prof->getDepartment() == dep; }); 
            }
            else if (c == 3) {
                std::string name = promptName("Enter name: "); 
                return allProfs.findBy([name](const Professor* prof) { return prof->getName() == name; }); 
            }
            else if (c == 4) { 
                int n = promptInt("Enter course count: "); 
                return allProfs.findBy([n](const Professor* prof) { return prof->getCount() == n; }); 
            }
            else if (c == 5) { 
                double avg = promptInt("Enter min average: "); 
                return allProfs.findBy([avg](const Professor* prof) { return prof->calculateAverageRating() > avg; }); 
            }
        }
        catch (const MissingObjectException& E) { std::cout << "\n[Not found] " << E.what() << ". Try again\n"; FileManager::writeLog(E.what()); }
        catch (const LanguageSchoolException& E) { std::cout << "\n[Search error] " << E.what() << ". Try again\n"; FileManager::writeLog(E.what()); }
    }
}
static Admin* findAdmin(const collection<Admin*>& allAdmins) {
    while (true) {
        std::cout << "\n1. By id\n2. By responsibility\n3. By name\n4. By course count\n0. Back\n";
        int c = promptInt("Your choice: ");
        if (c == 0) return nullptr;
        try {
            if (c == 1) { 
                int id = promptInt("Enter id: "); 
                return allAdmins.findBy([id](const Admin* adm) { return adm->getId() == id; }); 
            }
            else if (c == 2) { 
                std::string resp = promptName("Enter responsibility: "); 
                return allAdmins.findBy([resp](const Admin* adm) { return adm->getResponsibility() == resp; }); 
            }
            else if (c == 3) {
                std::string name = promptName("Enter name: ");
                return allAdmins.findBy([name](const Admin* adm) { return adm->getName() == name; }); 
            }
            else if (c == 4) { 
                int n = promptInt("Enter course count: "); 
                return allAdmins.findBy([n](const Admin* adm) { return adm->getCount() == n; }); 
            }
        }
        catch (const MissingObjectException& E) { std::cout << "\n[Not found] " << E.what() << ". Try again\n"; FileManager::writeLog(E.what()); }
        catch (const LanguageSchoolException& E) { std::cout << "\n[Search error] " << E.what() << ". Try again\n"; FileManager::writeLog(E.what()); }
    }
}

void mainMenu(collection<Course*>& allCourses, collection<Student*>& allStuds, collection<Professor*>& allProfs, collection<Admin*>& allAdmins) {
    while (true) {
        std::cout << "\n1. Find object in collection\n2. Get object from collection\n3. Add object to collection\n4. Remove object from collection\n5. Get collection size\n6. Clear collection\n7. Print\n8. Enroll menu\n9. Grade/Rating menu\n10. File menu\n11. Analytics menu\n0. Back\n";
        int c = promptInt("Your choice: ");
        if (c == 0) return;

        int subC;
        if (c == 1) {
            while (true) {
                std::cout << "\n1. Find student\n2. Find professor\n3. Find admin\n4. Find course\n0. Back\n";
                subC = promptInt("Your choice: ");
                if (subC == 0) break;
                if (subC == 1) { 
                    const auto* F = findStudent(allStuds); 
                    if (F) F->printInfo(); 
                }
                else if (subC == 2) { 
                    const auto* F = findProfessor(allProfs); 
                    if (F) F->printInfo(); 
                }
                else if (subC == 3) { 
                    const auto* F = findAdmin(allAdmins); 
                    if (F) F->printInfo();
                }
                else if (subC == 4) { 
                    const auto* F = findCourse(allCourses); 
                    if (F) F->printInfo(); 
                }
                else std::cout << "\nInvalid!";
            }
        }
        else if (c == 2) {
            while (true) {
                std::cout << "\n1. Get student\n2. Get professor\n3. Get admin\n4. Get course\n0. Back\n";
                subC = promptInt("Your choice: ");
                if (subC == 0) break;
                int idx = promptInt("Enter index: ");
                try {
                    if (subC == 1) { const auto* S = allStuds.get(idx); if (S) S->printInfo(); }
                    else if (subC == 2) { const auto* P = allProfs.get(idx); if (P) P->printInfo(); }
                    else if (subC == 3) { const auto* A = allAdmins.get(idx); if (A) A->printInfo(); }
                    else if (subC == 4) { const auto* C = allCourses.get(idx); if (C) C->printInfo(); }
                }
                catch (const CourseLimitViolationException& E) { std::cout << "\n[Index out of range] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
                catch (const LanguageSchoolException& E) { std::cout << "\n[Error] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
            }
        }
        else if (c == 3) {
            while (true) {
                std::cout << "\n1. Add student\n2. Add professor\n3. Add admin\n4. Add course\n0. Back\n";
                subC = promptInt("Your choice: ");
                if (subC == 0) break;

                try {
                    if (subC == 1) {
                        int id = promptUniqueId(allStuds, "Student id: ");
                        auto name = promptName("Name: ");
                        auto sid = promptName("Student ID: ");
                        addToCollection(std::make_unique<Student>(id, name, sid), allStuds);
                        FileManager::writeLog("Student (id " + std::to_string(id) + ") added successfully");
                    }
                    else if (subC == 2) {
                        int id = promptUniqueId(allProfs, "Professor id: ");
                        auto name = promptName("Name: ");
                        auto dep = promptName("Department: ");
                        addToCollection(std::make_unique<Professor>(id, name, dep), allProfs);
                        FileManager::writeLog("Professor (id " + std::to_string(id) + ") added successfully");
                    }
                    else if (subC == 3) {
                        int id = promptUniqueId(allAdmins, "Admin id: ");
                        auto name = promptName("Name: ");
                        auto resp = promptName("Responsibility: ");
                        addToCollection(std::make_unique<Admin>(id, name, resp), allAdmins);
                        FileManager::writeLog("Admin (id " + std::to_string(id) + ") added successfully");
                    }
                    else if (subC == 4) {
                        int id = promptUniqueId(allCourses, "Course id: ");
                        auto lang = promptName("Language: ");
                        auto lvl = promptName("Level: ");
                        int pid = promptInt("Professor id: ");

                        Professor* P = nullptr;
                        try {
                            P = allProfs.findBy([pid](const Professor* refP) { return refP->getId() == pid; });
                        }
                        catch (const MissingObjectException&) {
                            std::cout << "\nProfessor not found. Create a new one\n";
                            pid = promptUniqueId(allProfs, "New professor id: ");
                            auto name = promptName("New professor name: ");
                            auto dep = promptName("New professor department: ");
                            auto newProf = std::make_unique<Professor>(pid, name, dep);
                            P = newProf.get();
                            addToCollection(std::move(newProf), allProfs);
                            std::cout << "\n";
                        }
                        auto sch = promptName("Schedule: ");
                        int mx = promptInt("Max capacity: ");
                        addToCollection(std::make_unique<Course>(id, lang, lvl, P, sch, mx), allCourses); 
                        FileManager::writeLog("Course (id " + std::to_string(id) + ") added successfully");

                    }
                }
                catch (const UniqueIdDuplicationException& E) { std::cout << "\n[Duplicate ID] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
                catch (const InvalidDataException& E) { std::cout << "\n[Invalid data] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
                catch (const MissingObjectException& E) { std::cout << "\n[Missing object] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
                catch (const CourseLimitViolationException& E) { std::cout << "\n[Limit exceeded] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
                catch (const InvalidOperationException& E) { std::cout << "\n[Invalid operation] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
                catch (const LanguageSchoolException& E) { std::cout << "\n[Error] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
            }
        }
        else if (c == 4) {
            while (true) {
                std::cout << "\n1. Remove student\n2. Remove professor\n3. Remove admin\n4. Remove course\n0. Back\n";
                subC = promptInt("Your choice: ");
                if (subC == 0) break;
                try {
                    if (subC == 1) { 
                        Student* S = findStudent(allStuds); 
                        int id = S->getId();
                        if (S) {
                            removeFromCollection(S, allStuds);
                            FileManager::writeLog("Student (id " + std::to_string(id) + ") removed successfully");

                        }
                    }
                    else if (subC == 2) { 
                        Professor* P = findProfessor(allProfs); 
                        int id = P->getId();
                        if (P) {
                            removeFromCollection(P, allProfs);
                            FileManager::writeLog("Professor (id " + std::to_string(id) + ") removed successfully");
                        }
                    }
                    else if (subC == 3) { 
                        Admin* A = findAdmin(allAdmins); 
                        int id = A->getId();
                        if (A) {
                            removeFromCollection(A, allAdmins);
                            FileManager::writeLog("Admin (id " + std::to_string(id) + ") removed successfully");
                        }
                    }
                    else if (subC == 4) { 
                        Course* C = findCourse(allCourses); 
                        int id = C->getId();
                        if (C) {
                            removeFromCollection(C, allCourses);
                            FileManager::writeLog("Course (id " + std::to_string(id) + ") removed successfully");
                        }
                    }
                }
                catch (const MissingObjectException& E) { std::cout << "\n[Missing object] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
                catch (const LanguageSchoolException& E) { std::cout << "\n[Error] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
            }
        }
        else if (c == 5) {
            std::cout << "\n1. Students\n2. Professors\n3. Admins\n4. Courses\n0. Back\n";
            subC = promptInt("Your choice: ");
            if (subC == 1) getCollectionSize(allStuds);
            else if (subC == 2) getCollectionSize(allProfs);
            else if (subC == 3) getCollectionSize(allAdmins);
            else if (subC == 4) getCollectionSize(allCourses);
        }
        else if (c == 6) {
            std::cout << "\n1. Students\n2. Professors\n3. Admins\n4. Courses\n0. Back\n";
            subC = promptInt("Your choice: ");
            if (subC == 1) allStuds.clear();
            else if (subC == 2) allProfs.clear();
            else if (subC == 3) allAdmins.clear();
            else if (subC == 4) allCourses.clear();
        }
        else if (c == 7) printMenu(allCourses, allStuds, allProfs, allAdmins);
        else if (c == 8) enrollMenu(allCourses, allStuds, allProfs, allAdmins);
        else if (c == 9) evaluationMenu(allCourses, allStuds, allProfs, allAdmins);
        else if (c == 10) fileMenu(allCourses, allStuds, allProfs, allAdmins);
        else if (c == 11) analyticsMenu(allCourses, allStuds, allProfs, allAdmins);
        else std::cout << "Invalid\n";
    }
}

void printMenu(const collection<Course*>& allCourses, const collection<Student*>& allStuds, const collection<Professor*>& allProfs, const collection<Admin*>& allAdmins) {
    while (true) {
        std::cout << "\n1. All courses\n2. All students\n3. All professors\n4. All admins\n5. Course by id\n6. Student by id\n7. Professor by id\n8. Admin by id\n0. Back\n";
        int c = promptInt("Your choice: ");
        if (c == 0) return;
        try {
            if (c == 1) { for (const auto& crs : allCourses) crs->printInfo(); }
            else if (c == 2) { for (const auto& stud : allStuds) stud->printInfo(); }
            else if (c == 3) { for (const auto& prof : allProfs) prof->printInfo(); }
            else if (c == 4) { for (const auto& adm : allAdmins) adm->printInfo(); }
            else if (c == 5) { 
                int id = promptInt("id: "); 
                const auto* C = allCourses.findBy([id](const Course* crs) { return crs->getId() == id; });
                if (C) C->printInfo(); 
            }
            else if (c == 6) { 
                int id = promptInt("id: "); 
                const auto* S = allStuds.findBy([id](const Student* stud) { return stud->getId() == id; }); 
                if (S) S->printInfo(); 
            }
            else if (c == 7) { 
                int id = promptInt("id: "); 
                const auto* P = allProfs.findBy([id](const Professor* prof) { return prof->getId() == id; }); 
                if (P) P->printInfo(); 
            }
            else if (c == 8) { 
                int id = promptInt("id: "); 
                const auto* A = allAdmins.findBy([id](const Admin* adm) { return adm->getId() == id; }); 
                if (A) A->printInfo(); 
            }
        }
        catch (const MissingObjectException& E) { std::cout << "\n[Missing object] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
        catch (const LanguageSchoolException& E) { std::cout << "\n[Error] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
    }
}

void enrollMenu(const collection<Course*>& allCourses, const collection<Student*>& allStuds, const collection<Professor*>& allProfs, const collection<Admin*>& allAdmins) {
    while (true) {
        std::cout << "\n1. Add student to course\n2. Add professor to course\n3. Add admin to course\n4. Remove student from course\n5. Remove professor from course\n6. Remove admin from course\n0. Back\n";
        int c = promptInt("Your choice: ");
        if (c == 0) return;
        if (c < 1 || c > 6) { std::cout << "Invalid\n"; continue; }

        try {
            int cid = promptInt("Course id: ");
            Course* C = allCourses.findBy([cid](const Course* crs) { return crs->getId() == cid; });

            if (c == 1 || c == 4) {
                int sid = promptInt("Student id: ");
                Student* S = allStuds.findBy([sid](const Student* stud) { return stud->getId() == sid; });
                if (c == 1) { 
                    int before = S->getCount(); 
                    *S += C; 
                    if (S->getCount() > before) std::cout << "Student added!\n";
                    
                    FileManager::writeLog("Student (id " + std::to_string(sid) + ") added to course id " + std::to_string(cid));
                }
                else *C -= S;
            }
            else if (c == 2 || c == 5) {
                int pid = promptInt("Professor id: ");
                Professor* P = allProfs.findBy([pid](const Professor* prof) { return prof->getId() == pid; });
                if (c == 2) { 
                    int before = P->getCount(); 
                    *P += C; 
                    if (P->getCount() > before) std::cout << "Professor added!\n"; 

                    FileManager::writeLog("Professor (id " + std::to_string(pid) + ") added to course id " + std::to_string(cid));
                }
                else *C -= P;
            }
            else {
                int aid = promptInt("Admin id: ");
                Admin* A = allAdmins.findBy([aid](const Admin* adm) { return adm->getId() == aid; });
                if (c == 3) { 
                    int before = A->getCount(); *A += C; 
                    if (A->getCount() > before) std::cout << "Admin added!\n"; 

                    FileManager::writeLog("Admin (id " + std::to_string(aid) + ") added successfully");
                }
                else { 
                    int before = A->getCount(); 
                    *A -= C; if (A->getCount() < before) std::cout << "Admin removed!\n"; }
            }
        }
        catch (const CourseLimitViolationException& E) { std::cout << "\n[Limit exceeded] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
        catch (const InvalidOperationException& E) { std::cout << "\n[Invalid operation] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
        catch (const MissingObjectException& E) { std::cout << "\n[Missing object] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
        catch (const LanguageSchoolException& E) { std::cout << "\n[Error] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
    }
}

void evaluationMenu(const collection<Course*>& allCourses, const collection<Student*>& allStuds, const collection<Professor*>& allProfs, const collection<Admin*>& allAdmins) {
    while (true) {
        std::cout << "\n1. Add mark to student\n";
        std::cout << "2. Add rating to professor\n";
        std::cout << "0. Back\n";

        int c = promptInt("Your choice: ");
        if (c == 0) return;

        try {
            if (c == 1) {
                int sid = promptInt("Enter student id: ");
                Student* S = allStuds.findBy([sid](const Student* stud) { return stud->getId() == sid; });

                int mark = promptInt("Enter mark: ");
                S->addMark(mark);

                std::cout << "\nSuccess! Mark " << mark << " added to " << S->getName() << ".\n";
                std::cout << "Current average mark: " << S->calculateAverageMark() << "\n";

                FileManager::writeLog("To student (id " + std::to_string(sid) + ") successfully added mark(s)");
            }
            else if (c == 2) {
                int pid = promptInt("Enter professor id: ");
                Professor* P = allProfs.findBy([pid](const Professor* prof) { return prof->getId() == pid; });

                int rating = promptInt("Enter rating: ");
                P->rate(rating);

                std::cout << "\nSuccess! Rating " << rating << " added to Professor " << P->getName() << ".\n";
                std::cout << "Current average rating: " << P->calculateAverageRating() << "\n";

                FileManager::writeLog("To professor (id " + std::to_string(pid) + ") successfully added feedback(s)");
            }
            else std::cout << "Invalid choice!\n";
        }
        catch (const MissingObjectException& E) { std::cout << "\n[Not found] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
        catch (const InvalidOperationException& E) { std::cout << "\n[Invalid operation] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
        catch (const LanguageSchoolException& E) { std::cout << "\n[Error] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
    }
}

void fileMenu(const collection<Course*>& allCourses, const collection<Student*>& allStuds, const collection<Professor*>& allProfs, const collection<Admin*>& allAdmins) {
    while (true) {
        std::cout << "\n1. Save state\n";
        std::cout << "2. Load state\n";
        std::cout << "3. Add log\n";
        std::cout << "4. Create report\n";
        std::cout << "0. Back\n";

        int userChoice = promptInt("Your choice: ");
        if (userChoice == 0) return;

        try {
            if (userChoice == 1) {
                FileManager::saveState(allCourses, allStuds, allProfs, allAdmins);
                std::cout << "\n[Success] System saved\n";
            }
            else if (userChoice == 2) {
                FileManager::loadState(const_cast<collection<Course*>&>(allCourses), const_cast<collection<Student*>&>(allStuds), const_cast<collection<Professor*>&>(allProfs), const_cast<collection<Admin*>&>(allAdmins));
                std::cout << "\n[Success] System loaded\n";
            }
            else if (userChoice == 3) {
                std::string logMessage = promptName("Enter log message: ");
                FileManager::writeLog(logMessage);
                std::cout << "\n[Success] Log recorded\n";
            }
            else if (userChoice == 4) {
                FileManager::generateReport(allCourses, allStuds, allProfs, allAdmins);
                std::cout << "\n[Success] Report created\n";
            }
            else std::cout << "Invalid choice!\n";
        }
        catch (const FileException& E) { std::cout << "\n" << E.what() << "\n"; FileManager::writeLog(E.what()); }
        catch (const LanguageSchoolException& E) { std::cout << "\n[Error] " << E.what() << "\n"; FileManager::writeLog(E.what()); }
    }
}

void analyticsMenu(const collection<Course*>& allCourses, const collection<Student*>& allStuds, const collection<Professor*>& allProfs, const collection<Admin*>& allAdmins) {
    AnalyticsManager analytics;
    while (true) {
        std::cout << "\n1. Search by criteria\n2. Sort collections\n3. Count by criteria\n4. Group objects\n5. Statistics report\n0. Back\n";
        int c = promptInt("Your choice: ");
        if (c == 0) return;

        try {
            if (c == 1) {
                std::cout << "\n1. Courses\n2. Students\n3. Professors\n4. Admins\n0. Back\n";
                int subC = promptInt("Your choice: ");
                if (subC == 1) {
                    std::cout << "\n1. By language\n2. By language and level\n3. By min student count\n0. Back\n";
                    int f = promptInt("Your choice: ");
                    if (f == 1) {
                        std::string lang = promptName("Enter language: ");
                        if (lang.find_first_of("0123456789") != std::string::npos) throw InvalidDataException("Invalid language");
                        auto res = analytics.findByProperties(allCourses, [&](Course* C) { return C->getLanguage() == lang; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Course* C : res) C->printInfo();
                    }
                    else if (f == 2) {
                        std::string lang = promptName("Enter language: ");
                        if (lang.find_first_of("0123456789") != std::string::npos) throw InvalidDataException("Invalid language");
                        std::string lvl = promptName("Enter level: ");
                        auto res = analytics.findByProperties(allCourses, [&](Course* C) { return C->getLanguage() == lang && C->getLevel() == lvl; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Course* C : res) C->printInfo();
                    }
                    else if (f == 3) {
                        int minStuds = promptInt("Enter min student count: ");
                        auto res = analytics.findByProperties(allCourses, [&](Course* C) { return C->getStudentCount() >= minStuds; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Course* C : res) C->printInfo();
                    }
                }
                else if (subC == 2) {
                    std::cout << "\n1. By name\n2. By course count\n3. By min average mark\n0. Back\n";
                    int f = promptInt("Your choice: ");
                    if (f == 1) {
                        std::string name = promptName("Enter name: ");
                        if (name.find_first_of("0123456789") != std::string::npos) throw InvalidDataException("Invalid name");
                        auto res = analytics.findByProperties(allStuds, [&](Student* S) { return S->getName() == name; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Student* S : res) S->printInfo();
                    }
                    else if (f == 2) {
                        int cnt = promptInt("Enter course count: ");
                        auto res = analytics.findByProperties(allStuds, [&](Student* S) { return S->getCount() == cnt; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Student* S : res) S->printInfo();
                    }
                    else if (f == 3) {
                        int minAvg = promptInt("Enter min average mark: ");
                        auto res = analytics.findByProperties(allStuds, [&](Student* S) { return S->getMarksSize() > 0 && S->calculateAverageMark() >= minAvg; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Student* S : res) S->printInfo();
                    }
                }
                else if (subC == 3) {
                    std::cout << "\n1. By department\n2. By course count\n3. By min average rating\n0. Back\n";
                    int f = promptInt("Your choice: ");
                    if (f == 1) {
                        std::string dep = promptName("Enter department: ");
                        if (dep.find_first_of("0123456789") != std::string::npos) throw InvalidDataException("Invalid department");
                        auto res = analytics.findByProperties(allProfs, [&](Professor* P) { return P->getDepartment() == dep; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Professor* P : res) P->printInfo();
                    }
                    else if (f == 2) {
                        int cnt = promptInt("Enter course count: ");
                        auto res = analytics.findByProperties(allProfs, [&](Professor* P) { return P->getCount() == cnt; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Professor* P : res) P->printInfo();
                    }
                    else if (f == 3) {
                        int minRating = promptInt("Enter min average rating: ");
                        auto res = analytics.findByProperties(allProfs, [&](Professor* P) { return P->getFeedbacksSize() > 0 && P->calculateAverageRating() >= minRating; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Professor* P : res) P->printInfo();
                    }
                }
                else if (subC == 4) {
                    std::cout << "\n1. By responsibility\n2. By course count\n0. Back\n";
                    int f = promptInt("Your choice: ");
                    if (f == 1) {
                        std::string resp = promptName("Enter responsibility: ");
                        if (resp.find_first_of("0123456789") != std::string::npos) throw InvalidDataException("Invalid responsibility");
                        auto res = analytics.findByProperties(allAdmins, [&](Admin* A) { return A->getResponsibility() == resp; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Admin* A : res) A->printInfo();
                    }
                    else if (f == 2) {
                        int cnt = promptInt("Enter course count: ");
                        auto res = analytics.findByProperties(allAdmins, [&](Admin* A) { return A->getCount() == cnt; });
                        if (res.empty()) std::cout << "\nNothing found\n";
                        for (Admin* A : res) A->printInfo();
                    }
                }
            }
            else if (c == 2) {
                std::cout << "\n1. Courses by student count\n2. Students by average mark\n3. Professors by average rating\n4. Admins by workload\n0. Back\n";
                int subC = promptInt("Your choice: ");
                if (subC == 1) {
                    auto sorted = analytics.sortByProperties(allCourses, [](Course* C1, Course* C2) { return C1->getStudentCount() > C2->getStudentCount(); });
                    for (Course* C : sorted) C->printInfo();
                }
                else if (subC == 2) {
                    auto sorted = analytics.sortByProperties(allStuds, [](Student* S1, Student* S2) {
                        double avg1 = (S1->getMarksSize() > 0) ? S1->calculateAverageMark() : -1.0;
                        double avg2 = (S2->getMarksSize() > 0) ? S2->calculateAverageMark() : -1.0;
                        return avg1 > avg2;
                        });
                    for (Student* S : sorted) S->printInfo();
                }
                else if (subC == 3) {
                    auto sorted = analytics.sortByProperties(allProfs, [](Professor* P1, Professor* P2) {
                        double avg1 = (P1->getFeedbacksSize() > 0) ? P1->calculateAverageRating() : -1.0;
                        double avg2 = (P2->getFeedbacksSize() > 0) ? P2->calculateAverageRating() : -1.0;
                        return avg1 > avg2;
                        });
                    for (Professor* P : sorted) P->printInfo();
                }
                else if (subC == 4) {
                    auto sorted = analytics.sortByProperties(allAdmins, [](Admin* A1, Admin* A2) { return A1->calculateWorkload() > A2->calculateWorkload(); });
                    for (Admin* A : sorted) A->printInfo();
                }
            }
            else if (c == 3) {
                std::cout << "\n1. Courses\n2. Students\n3. Professors\n4. Admins\n0. Back\n";
                int subC = promptInt("Your choice: ");
                if (subC == 1) {
                    std::cout << "\n1. By language\n2. By level\n3. By student count\n0. Back\n";
                    int f = promptInt("Your choice: ");
                    if (f == 1) {
                        std::string lang = promptName("Enter language: ");
                        if (lang.find_first_of("0123456789") != std::string::npos) throw InvalidDataException("Invalid language");
                        std::cout << "\nCount: " << analytics.countByField(allCourses, &Course::getLanguage, lang) << "\n";
                    }
                    else if (f == 2) {
                        std::string lvl = promptName("Enter level: ");
                        std::cout << "\nCount: " << analytics.countByField(allCourses, &Course::getLevel, lvl) << "\n";
                    }
                    else if (f == 3) {
                        int cnt = promptInt("Enter student count: ");
                        std::cout << "\nCount: " << analytics.countByField(allCourses, &Course::getStudentCount, cnt) << "\n";
                    }
                }
                else if (subC == 2) {
                    std::cout << "\n1. By course count\n2. By marks count\n3. By min average mark\n0. Back\n";
                    int f = promptInt("Your choice: ");
                    if (f == 1) {
                        int cnt = promptInt("Enter course count: ");
                        std::cout << "\nCount: " << analytics.countByField(allStuds, &Student::getCount, cnt) << "\n";
                    }
                    else if (f == 2) {
                        int cnt = promptInt("Enter marks count: ");
                        std::cout << "\nCount: " << analytics.countByField(allStuds, &Student::getMarksSize, cnt) << "\n";
                    }
                    else if (f == 3) {
                        int minAvg = promptInt("Enter min average mark: ");
                        int cnt = analytics.countByProperty(allStuds, [&](Student* S) { return S->getMarksSize() > 0 && S->calculateAverageMark() >= minAvg; });
                        std::cout << "\nCount: " << cnt << "\n";
                    }
                }
                else if (subC == 3) {
                    std::cout << "\n1. By department\n2. By course count\n3. By feedbacks count\n4. By min average rating\n0. Back\n";
                    int f = promptInt("Your choice: ");
                    if (f == 1) {
                        std::string dep = promptName("Enter department: ");
                        if (dep.find_first_of("0123456789") != std::string::npos) throw InvalidDataException("Invalid department");
                        std::cout << "\nCount: " << analytics.countByField(allProfs, &Professor::getDepartment, dep) << "\n";
                    }
                    else if (f == 2) {
                        int cnt = promptInt("Enter course count: ");
                        std::cout << "\nCount: " << analytics.countByField(allProfs, &Professor::getCount, cnt) << "\n";
                    }
                    else if (f == 3) {
                        int cnt = promptInt("Enter feedbacks count: ");
                        std::cout << "\nCount: " << analytics.countByField(allProfs, &Professor::getFeedbacksSize, cnt) << "\n";
                    }
                    else if (f == 4) {
                        int minRating = promptInt("Enter min average rating: ");
                        int cnt = analytics.countByProperty(allProfs, [&](Professor* P) { return P->getFeedbacksSize() > 0 && P->calculateAverageRating() >= minRating; });
                        std::cout << "\nCount: " << cnt << "\n";
                    }
                }
                else if (subC == 4) {
                    std::cout << "\n1. By responsibility\n2. By course count\n0. Back\n";
                    int f = promptInt("Your choice: ");
                    if (f == 1) {
                        std::string resp = promptName("Enter responsibility: ");
                        if (resp.find_first_of("0123456789") != std::string::npos) throw InvalidDataException("Invalid responsibility");
                        std::cout << "\nCount: " << analytics.countByField(allAdmins, &Admin::getResponsibility, resp) << "\n";
                    }
                    else if (f == 2) {
                        int cnt = promptInt("Enter course count: ");
                        std::cout << "\nCount: " << analytics.countByField(allAdmins, &Admin::getCount, cnt) << "\n";
                    }
                }
                }
            else if (c == 4) {
                    std::cout << "\n1. Courses by language\n2. Students by course presence\n3. Professors by department\n4. Admins by workload\n0. Back\n";
                    int subC = promptInt("Your choice: ");
                    if (subC == 1) analytics.printGroupedCoursesByLanguage(allCourses);
                    else if (subC == 2) analytics.printGroupedStudentsByCoursePresence(allStuds);
                    else if (subC == 3) analytics.printGroupedProfessorsByDepartment(allProfs);
                    else if (subC == 4) analytics.printGroupedAdminsByWorkload(allAdmins);
                    }
            else if (c == 5) {
                        std::cout << "\n1. Course statistics\n2. Student statistics\n3. Professor statistics\n4. Admin statistics\n5. Full report\n0. Back\n";
                        int subC = promptInt("Your choice: ");
                        if (subC == 1) analytics.printCourseStats(allCourses);
                        else if (subC == 2) analytics.printStudentStats(allStuds);
                        else if (subC == 3) analytics.printProfessorStats(allProfs);
                        else if (subC == 4) analytics.printAdminStats(allAdmins);
                        else if (subC == 5) {
                            analytics.printCourseStats(allCourses);
                            std::cout << "\n";
                            analytics.printStudentStats(allStuds);
                            std::cout << "\n";
                            analytics.printProfessorStats(allProfs);
                            std::cout << "\n";
                            analytics.printAdminStats(allAdmins);
                        }
                        }
            else std::cout << "Invalid choice!\n";
            }
        catch (const InvalidDataException& E) {
        std::cout << "\n[Invalid input] " << E.what() << "\n";
        FileManager::writeLog(E.what());
        }
        catch (const LanguageSchoolException& E) {
        std::cout << "\n[Analytics error] " << E.what() << "\n";
        FileManager::writeLog(E.what());
        }
    }
}