#include <iostream>
#include <string>
#include <memory>
#include "Course.h"
#include "Professor.h"
#include "Student.h"
#include "Admin.h"
#include "Collection.h"
#include "Menu.h"
#include "FileManager.h"

int main() {
    FileManager::writeLog("Program launched");
    collection<Professor*> allProfs;
    collection<Student*> allStuds;
    collection<Course*> allCourses;
    collection<Admin*> allAdmins;
    
    try {
        initTestData(allProfs, allStuds, allCourses, allAdmins);
        mainMenu(allCourses, allStuds, allProfs, allAdmins);
    }
    catch (const LanguageSchoolException& E) { std::cerr << "Error. Program will be closed safely\n"; FileManager::writeLog(E.what());
    }

    for (auto C : allCourses) delete C;
    for (auto P : allProfs) delete P;
    for (auto S : allStuds) delete S;
    for (auto A : allAdmins) delete A;

    FileManager::writeLog("Program closed safely");
    return 0;
}