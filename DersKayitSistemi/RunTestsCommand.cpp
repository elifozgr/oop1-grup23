// RunTestsCommand.cpp
// Yazan: Elif Ozgur
// Tarih: 23.12.2026

#include "RunTestsCommand.h"
#include "UserTest.h"
#include "AssessmentTest.h"
#include "CourseTest.h"
#include "DepartmentTest.h"
#include <iostream>
using namespace std;

string RunTestsCommand::getLabel() const {
    return "Testleri calistir";
}

void RunTestsCommand::execute() {
    UserTest::run();
    cout << endl;
    AssessmentTest::run();
    cout << endl;
    CourseTest::run();
    cout << endl;
    DepartmentTest::run();
}