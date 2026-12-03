#pragma once
#include <map>
#include <set>
#include <algorithm>
#include <vector>
#include "Collection.h"
#include "Course.h"
#include "Student.h"
#include "Professor.h"
#include "Admin.h"

class AnalyticsManager {

public:
	template<typename Obj, typename Lambda> std::vector<Obj*> findByProperties(const collection<Obj*>& C, Lambda property) const {
		std::vector<Obj*> result;
		std::copy_if(C.begin(), C.end(), std::back_inserter(result), property);
		return result;
	}

	template<typename Obj, typename Lambda> std::vector<Obj*> sortByProperties(const collection<Obj*>& C, Lambda property) const {
		std::vector<Obj*>sorted(C.begin(), C.end());
		std::sort(sorted.begin(), sorted.end(), property);
		return sorted;
	}

	template<typename Obj, typename Lambda> Obj* getMin(const collection<Obj*>& C, Lambda property) const {
		auto min = std::min_element(C.begin(), C.end(), property);
		if (min != C.end()) return *min;
		else return nullptr;
	}

	template<typename Obj, typename Lambda> Obj* getMax(const collection<Obj*>& C, Lambda property) const {
		auto max = std::max_element(C.begin(), C.end(), property);
		if (max != C.end()) return *max;
		else return nullptr;
	}

	template<typename Obj, typename Lambda> int countByProperty(const collection<Obj*>& C, Lambda property) const {
		return static_cast<int>(std::count_if(C.begin(), C.end(), property));
	}

	template<typename Obj, typename Lambda> auto groupByProperty(const collection<Obj*>& C, Lambda key) const {
		using KeyType = decltype(key(std::declval<Obj*>()));
		std::map<KeyType, std::vector<Obj*>> groups;

		for (Obj* O : C) groups[key(O)].push_back(O);

		return groups;
	}

	template<typename Obj, typename Lambda> auto getUniqueValues(const collection<Obj*>& C, Lambda key) const {
		using KeyType = decltype(key(std::declval<Obj*>()));
		std::set<KeyType> uniqueSet;

		for (Obj* O : C) uniqueSet.insert(key(O));

		return uniqueSet;
	}

	template<typename Obj, typename Lambda> auto countByCategory(const collection<Obj*>& C, Lambda key) const {
		using KeyType = decltype(key(std::declval<Obj*>()));
		std::map<KeyType, int> stats;

		for (Obj* O : C) stats[key(O)]++;

		return stats;
	}

	template<typename Obj, typename Getter, typename Value> int countByField(const collection<Obj*>& C, Getter getter, const Value& targetValue) const {
		return countByProperty(C, [&](Obj* O) {
			return (O->*getter)() == targetValue;
		});
	}

	void printCourseStats(const collection<Course*>& allCourses);
	void printStudentStats(const collection<Student*>& allStuds);
	void printProfessorStats(const collection<Professor*>& allProfs);
	void printAdminStats(const collection<Admin*>& allAdmins);

	void printGroupedCoursesByLanguage(const collection<Course*>& allCourses);
	void printGroupedStudentsByCoursePresence(const collection<Student*>& allStuds);
	void printGroupedProfessorsByDepartment(const collection<Professor*>& allProfs);
	void printGroupedAdminsByWorkload(const collection<Admin*>& allAdmins);
};