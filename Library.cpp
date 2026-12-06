// Library.cpp
#include "Library.h"
#include <algorithm>
#include <string>
#include <chrono>
#include <ctime>

std::string toLower(const std::string& str) {
	std::string res = str;
	int len = res.length();
	for (int i = 0;i < len;i++) {
		if (res[i] >= 'A' && res[i] <= 'Z') {
			res[i] += 32;
		}
	}
	return res;
}

Library::Library() : current_id(0) {}

void Library::addBook(const std::string& name, const std::string& author) {
	auto now = std::chrono::system_clock::now();
	std::time_t now_time = std::chrono::system_clock::to_time_t(now);
	books.push_back(Book(name, author, current_id++, now_time));
}

void Library::addBook(const std::string& name, const std::string& author, bool isBorrowed, time_t addTime) {
	books.push_back(Book(name, author, current_id++, addTime, isBorrowed));
}

void Library::deleteBook(unsigned int target) {
	auto it = std::find_if(books.begin(), books.end(), 
		[target](const Book& book) {
			return book.id == target;
		}
	);
	if (it != books.end()) {
		books.erase(it);
	}else {
		throw "id does not exist";
	}
}

void Library::borrowBook(unsigned int target) {
	auto it = std::find_if(books.begin(), books.end(),
		[target](const Book& book) {
			return book.id == target;
		}
	);
	if (it != books.end()) {
		it->isBorrowed = true;
	}
	else {
		throw "id does not exist";
	}
}

void Library::returnBook(unsigned int target) {
	auto it = std::find_if(books.begin(), books.end(),
		[target](const Book& book) {
			return book.id == target;
		}
	);
	if (it != books.end()) {
		it->isBorrowed = false;
	}
	else {
		throw "id does not exist";
	}
}

std::vector<Book> Library::findBooks(std::string keyword) const {
	keyword = toLower(keyword);
	std::vector<Book> res;
	for (const Book& book : books) {
		if (toLower(book.name).find(keyword) != std::string::npos || toLower(book.author).find(keyword) != std::string::npos) {
			res.push_back(book);
		}
	}
	return res;
}

std::vector<Book> Library::findNotBorrowedBooks(std::string keyword) const {
	keyword = toLower(keyword);
	std::vector<Book> res;
	for (const Book& book : books) {
		if (book.isBorrowed == false && (toLower(book.name).find(keyword) != std::string::npos || toLower(book.author).find(keyword) != std::string::npos)) {
			res.push_back(book);
		}
	}
	return res;
}

std::vector<Book> Library::findBorrowedBooks(std::string keyword) const {
	keyword = toLower(keyword);
	std::vector<Book> res;
	for (const Book& book : books) {
		if (book.isBorrowed == true && (toLower(book.name).find(keyword) != std::string::npos || toLower(book.author).find(keyword) != std::string::npos)) {
			res.push_back(book);
		}
	}
	return res;
}

std::vector<Book> Library::getBooks() const{
	return books;
}
