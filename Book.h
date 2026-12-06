// Book.h
#ifndef BOOK
#define BOOK

#include <string>
#include <chrono>
#include <ctime>

struct Book {
	std::string name;
	std::string author;
	unsigned int id;
	bool isBorrowed;
	std::time_t addTime;
	Book(const std::string &n, const std::string &au, const unsigned int &i, const std::time_t &t, bool bo = false) : name(n), author(au), id(i), isBorrowed(bo), addTime(t) {}
};

#endif // BOOK
