#include <iostream>
#include <numeric>
#include "AnalyticsManager.h"

void AnalyticsManager::printCourseStats(const collection<Course*>& allCourses) {
	std::cout << "Course statistic\n";

	std::cout << "\nCourse count by language and level:\n";
	auto stats = countByCategory(allCourses, [](Course* C) {
		return C->getLanguage() + " (" + C->getLevel() + " level)";
	});
	for (const auto& [category, count] : stats) std::cout << category << ": " << count << " course(s)\n";

	std::cout << "\nCourse count by language and schedule:\n";
	stats = countByCategory(allCourses, [](Course* C) {
		return C->getLanguage() + " (" + C->getSchedule() + ")";
	});
	for (const auto& [category, count] : stats) std::cout << category << ": " << count << " course(s)\n";

	std::cout << "\nCourse count by level and schedule:\n";
	stats = countByCategory(allCourses, [](Course* C) {
		return C->getLevel() + " (" + C->getSchedule() + ")";
		});
	for (const auto& [category, count] : stats) std::cout << category << ": " << count << " course(s)\n";

	std::cout << "\nCourse count by language:\n";
	stats = countByCategory(allCourses, [](Course* C) {
		return C->getLanguage();
	});
	for (const auto& [category, count] : stats) std::cout << category << ": " << count << " course(s)\n";

	std::cout << "\nCourse count by level:\n";
	stats = countByCategory(allCourses, [](Course* C) {
		return C->getLevel();
	});
	for (const auto& [category, count] : stats) std::cout << category << ": " << count << " course(s)\n";

	std::cout << "\nCourse count by schedule:\n";
	stats = countByCategory(allCourses, [](Course* C) {
		return C->getSchedule();
	});
	for (const auto& [category, count] : stats) std::cout << category << ": " << count << " course(s)\n";
	
	auto uniqueLangs = getUniqueValues(allCourses, [](Course* C) { return C->getLanguage(); });
	std::cout << "\nTotal unique languages: " << uniqueLangs.size() << "\n";

	int totalStudents = std::accumulate(allCourses.begin(), allCourses.end(), 0, [](int sum, Course* C) {
		return sum + C->getStudentCount();
	});
	std::cout << "\nTotal enrolled students in all courses: " << totalStudents << "\n";

}
void AnalyticsManager::printStudentStats(const collection<Student*>& allStuds) {
	std::cout << "Student statistic\n";

	std::cout << "Student count by marks:\n";
	std::map<int, int> studMarkStats;

	for (Student* S : allStuds) {
		auto marks = S->getMarks();
		std::set<int> uniqueMarks(marks.begin(), marks.end());
		for (int mark : uniqueMarks) studMarkStats[mark]++;
	}
	for (const auto& [mark, count] : studMarkStats) std::cout << "Mark " << mark << ": " << count << " student(s)\n";

	std::cout << "Student count by marks count:\n";
	auto marksStats = countByCategory(allStuds, [](Student* S) {
		return S->getMarksSize();
	});
	for (const auto& [category, count] : marksStats) std::cout << category << ": " << count << " student(s)\n";

	auto ratedStuds = findByProperties(allStuds, [](Student* S) {
		return S->getMarksSize() > 0;
		});

	if (!ratedStuds.empty()) {
		Student* bestStud = *std::max_element(ratedStuds.begin(), ratedStuds.end(), [](Student* S1, Student* S2) {
			return S1->calculateAverageMark() < S2->calculateAverageMark();
		});
		std::cout << "Best student: " << bestStud->getName() << " (average: " << bestStud->calculateAverageMark() << ")\n";

		Student* worstStud = *std::min_element(ratedStuds.begin(), ratedStuds.end(), [](Student* S1, Student* S2) {
			return S1->calculateAverageMark() < S2->calculateAverageMark();
		});
		std::cout << "Worst student: " << worstStud->getName() << " (average: " << worstStud->calculateAverageMark() << ")\n";
	}
	else std::cout << "No students with marks yet\n";
}

void AnalyticsManager::printProfessorStats(const collection<Professor*>& allProfs) {
	std::cout << "Professor statistic\n";

	std::cout << "Professor count by department:\n";
	auto stats = countByCategory(allProfs, [](Professor* P) {
		return P->getDepartment();
	});
	for (const auto& [category, count] : stats) std::cout << category << ": " << count << " professor(s)\n";

	std::cout << "Professor count by feedbacks:\n";
	std::map<int, int> profFeedbacksStats;

	for (Professor* P : allProfs) {
		auto fbs = P->getFeedbacks();
		std::set<int> uniqueFeedbacks(fbs.begin(), fbs.end());
		for (int fb : uniqueFeedbacks) profFeedbacksStats[fb]++;
	}
	for (const auto& [fb, count] : profFeedbacksStats) std::cout << "Feedback " << fb << ": " << count << " professor(s)\n";

	std::cout << "Professor count by feedbacks count:\n";
	auto feedbacksStats = countByCategory(allProfs, [](Professor* P) {
		return P->getFeedbacksSize();
	});
	for (const auto& [category, count] : feedbacksStats) std::cout << category << ": " << count << " professor(s)\n";

	auto ratedProfs = findByProperties(allProfs, [](Professor* P) {
		return P->getFeedbacksSize() > 0;
	});

	if (!ratedProfs.empty()) {
		Professor* bestProf = *std::max_element(ratedProfs.begin(), ratedProfs.end(), [](Professor* P1, Professor* P2) {
			return P1->calculateAverageRating() < P2->calculateAverageRating();
		});
		std::cout << "Best professor: " << bestProf->getName() << " (average: " << bestProf->calculateAverageRating() << ")\n";

		Professor* worstProf = *std::min_element(ratedProfs.begin(), ratedProfs.end(), [](Professor* P1, Professor* P2) {
			return P1->calculateAverageRating() < P2->calculateAverageRating();
		});
		std::cout << "Worst professor: " << worstProf->getName() << " (average: " << worstProf->calculateAverageRating() << ")\n";
	}
	else std::cout << "No professors with feedbacks yet\n";
}

void AnalyticsManager::printAdminStats(const collection<Admin*>& allAdmins) {
	std::cout << "Admin statistic:\n";

	std::cout << "Admin count by responsibility:\n";
	auto stats = countByCategory(allAdmins, [](Admin* A) {
		return A->getResponsibility();
	});
	for (const auto& [category, count] : stats) std::cout << category << ": " << count << " admin(s)\n";

	Admin* busiestAdmin = getMax(allAdmins, [](Admin* A1, Admin* A2) {
		return A1->calculateWorkload() < A2->calculateWorkload();
	});
	if (busiestAdmin) {
	std::cout << "Highest workload admin: " << busiestAdmin->getName() << " (" << busiestAdmin->calculateWorkload() << ")\n";
	}
}

void AnalyticsManager::printGroupedCoursesByLanguage(const collection<Course*>& allCourses) {
	auto groups = groupByProperty(allCourses, [](Course* C) {
		return C->getLanguage();
	});

	for (const auto& [language, courseList] : groups) {
		std::cout << "\nLanguage: " << language << " (" << courseList.size() << ")\n";
		for (Course* C : courseList) C->printInfo();
	}
}
void AnalyticsManager::printGroupedProfessorsByDepartment(const collection<Professor*>& allProfs) {
	auto groups = groupByProperty(allProfs, [](Professor* P) {
		return P->getDepartment();
	});

	for (const auto& [dep, profsList] : groups) {
		std::cout << "\nDepartment: " << dep << " (" << profsList.size() << ")\n";
		for (Professor* P : profsList) P->printInfo();
	}
}
void AnalyticsManager::printGroupedAdminsByWorkload(const collection<Admin*>& allAdmins) {
	auto groups = groupByProperty(allAdmins, [](Admin* A) {
		return A->calculateWorkload();
	});

	for (const auto& [load, adminslist] : groups) {
		std::cout << "\nWorload: " << load << " (" << adminslist.size() << ")\n";
		for (Admin* A : adminslist) A->printInfo();
	}
}
void AnalyticsManager::printGroupedStudentsByCoursePresence(const collection<Student*>& allStuds) {
	auto groups = groupByProperty(allStuds, [](Student* S) -> std::string {
		if (S->calculateWorkload() > 0) return "Enrolled in courses";
		else return "Not enrolled";
	});
	for (const auto& [status, studList] : groups) {
		std::cout << "\nStatus: " << status << " (" << studList.size() << ")\n";
		for (Student* S : studList) S->printInfo();
	}
}

