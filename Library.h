// Library.h
#ifndef LIBRARY
#define LIBRARY

#include <vector>
#include <string>
#include <chrono>
#include <ctime>
#include "Book.h"

class Library {
private:
	std::vector<Book> books;
	unsigned int current_id;

public:
	Library();

	// 添加图书
	void addBook(const std::string &name,const std::string &author);

	void addBook(const std::string& name, const std::string& author, bool isBorrowed, time_t addTime);

	// 按id删除图书
	void deleteBook(unsigned int id);

	// 按id借阅图书
	void borrowBook(unsigned int id);

	// 按id归还图书
	void returnBook(unsigned int id);

	// 查找书名、作者中含有关键字的所有图书
	std::vector<Book> findBooks(std::string keyword) const;

	// 查找书名、作者中含有关键字的所有未借出图书
	std::vector<Book> findNotBorrowedBooks(std::string keyword) const;

	// 查找书名、作者中含有关键字的所有已借出图书
	std::vector<Book> findBorrowedBooks(std::string keyword) const;

	// 返回所有图书
	std::vector<Book> getBooks() const;
};

#endif // LIBRARY
