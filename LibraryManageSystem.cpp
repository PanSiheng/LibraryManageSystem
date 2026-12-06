// LibraryManageSystem.cpp
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <fstream>
#include "Book.h"
#include "Library.h"

static bool isNum(std::string num) {
	for (char c : num) {
		if (c < '0' || c > '9') {
			return false;
		}
	}
	return true;
}

static int toNum(std::string num) {
	int res = 0;
	for (char c : num) {
		res = res * 10 + (c - '0');
	}
	return res;
}

static long long toNumll(std::string num) {
	long long res = 0;
	long long sign = 1;
	for (char c : num) {
		if (c == '-') {
			sign = -1;
		}
		else {
			res = res * 10 + (c - '0');
		}
	}
	return res * sign;
}

static void printBooks(const std::vector<Book> &books) {
	std::cout << std::setw(6) << std::left << "编号"
		<< std::setw(30) << "书名"
		<< std::setw(16) << "作者"
		<< std::setw(10) << "借出状态"
		<< std::setw(20) << "添加时间" << "\n";
	std::cout << std::right << std::setw(0) << std::string(82, '-') << "\n";
	int cnt = 1;
	for (const Book& book : books) {
		std::time_t add_time = book.addTime;
		std::tm add_tm = {};
#ifdef _WIN32
		if (localtime_s(&add_tm, &add_time) == 0) {
#else
		if (localtime_r(&add_time, &add_tm) != nullptr) {
#endif
			char buffer[128] = {};
			if (std::strftime(buffer, sizeof(buffer), "%y/%m/%d %H:%M", &add_tm)) {
				std::cout << std::setw(6) << std::left << cnt++
					<< std::setw(30) << book.name
					<< std::setw(16) << book.author
					<< std::setw(10) << ((book.isBorrowed) ? ("已借出") : ("未借出"))
					<< std::setw(20) << buffer << "\n";
			}
			else {
				std::cout << "很抱歉，但是此添加时间过长。\n";
				cnt++;
			}
		}
		else {
			std::cout << "很抱歉，但是程序内部出了些问题。\n";
			cnt++;
		}
	}
}

int main() {
	Library library;
	std::ifstream inFile("books.dat");
	if (inFile.is_open()) {
		std::string name, author, isBorrowedStr, addTimeStr;
		bool isBorrowed;
		long long addTime;
		while (std::getline(inFile, name)) {
			if (name.empty()) {
				continue;
			}
			std::getline(inFile, author);
			std::getline(inFile, isBorrowedStr);
			isBorrowed = (isBorrowedStr == "1");
			std::getline(inFile, addTimeStr);
			addTime = toNumll(addTimeStr);
			library.addBook(name, author, isBorrowed, addTime);
		}
	}
	std::cout << "---------------------欢迎使用图书管理系统---------------------\n";
	while (true) {
		std::cout << "如需添加图书，请按1\n";
		std::cout << "如需删除图书，请按2\n";
		std::cout << "如需查找图书，请按3\n";
		std::cout << "如需显示所有图书，请按4\n";
		std::cout << "如需借阅图书，请按5\n";
		std::cout << "如需归还图书，请按6\n";
		std::cout << "如需退出系统，请按0\n";
		std::string input;
		std::cin >> input;
		std::cin.ignore();
		if (input == "1") {
			// 添加图书
			std::string name;
			std::string author;
			std::cout << "请输入书名(输入CANCEL取消添加图书)：";
			std::getline(std::cin, name);
			if (name == "CANCEL") {
				std::cout << "已取消。\n";
			}
			else {
				std::cout << "请输入作者：";
				std::getline(std::cin, author);
				library.addBook(name, author);
				std::cout << "已添加。\n";
			}
		}
		else if (input == "2") {
			// 删除图书
			std::string keyword;
			std::cout << "请输入书本关键词：";
			std::getline(std::cin, keyword);
			std::vector<Book> books = library.findBooks(keyword);
			if (books.empty()) {
				std::cout << "很抱歉，未找到图书。\n";
			}
			else {
				printBooks(books);
				std::string number;
				std::cout << "请输入要删除的那本书的编号(输入0取消删除图书)：";
				std::cin >> number;
				if (number == "0") {
					std::cout << "已取消。\n";
				}
				else if (!isNum(number)) {
					std::cout << "很抱歉，但是当前暂不支持此格式。\n";
				}
				else {
					int num = toNum(number);
					if ((num - 1) < 0 || (num - 1) >= (int)books.size()) {
						std::cout << "很抱歉，但是似乎您输入的编号不在范围内。\n";
					}
					else {
						library.deleteBook(books[num - 1].id);
						std::cout << "已删除。\n";
					}
				}
			}
		}
		else if (input == "3") {
			// 查找图书
			std::string keyword;
			std::cout << "请输入书本关键词：";
			std::getline(std::cin, keyword);
			std::vector<Book> books = library.findBooks(keyword);
			if (books.empty()) {
				std::cout << "很抱歉，未找到图书。\n";
			}
			else {
				printBooks(books);
			}
		}
		else if (input == "4") {
			// 显示全部图书
			std::vector<Book> books = library.getBooks();
			if (books.empty()) {
				std::cout << "目前还没有图书。\n";
			}
			else {
				printBooks(books);
			}
		}
		else if (input == "5"){
			// 借阅图书
			std::string keyword;
			std::cout << "请输入书本关键词：";
			std::getline(std::cin, keyword);
			std::vector<Book> books = library.findNotBorrowedBooks(keyword);
			if (books.empty()) {
				std::cout << "很抱歉，未找到图书。\n";
			}
			else {
				printBooks(books);
				std::string number;
				std::cout << "请输入要借阅的那本书的编号(输入0取消借阅图书)：";
				std::cin >> number;
				if (number == "0") {
					std::cout << "已取消。\n";
				}
				else if (!isNum(number)) {
					std::cout << "很抱歉，但是当前暂不支持此格式。\n";
				}
				else {
					int num = toNum(number);
					if ((num - 1) < 0 || (num - 1) >= (int)books.size()) {
						std::cout << "很抱歉，但是似乎您输入的编号不在范围内。\n";
					}
					else {
						library.borrowBook(books[num - 1].id);
						std::cout << "已借阅。\n";
					}
				}
			}
		}
		else if (input == "6") {
			// 归还图书
			std::string keyword;
			std::cout << "请输入书本关键词：";
			std::getline(std::cin, keyword);
			std::vector<Book> books = library.findBorrowedBooks(keyword);
			if (books.empty()) {
				std::cout << "很抱歉，未找到图书。\n";
			}
			else {
				printBooks(books);
				std::string number;
				std::cout << "请输入要归还的那本书的编号(输入0取消归还图书)：";
				std::cin >> number;
				if (number == "0") {
					std::cout << "已取消。\n";
				}
				else if (!isNum(number)) {
					std::cout << "很抱歉，但是当前暂不支持此格式。\n";
				}
				else {
					int num = toNum(number);
					if ((num - 1) < 0 || (num - 1) >= (int)books.size()) {
						std::cout << "很抱歉，但是似乎您输入的编号不在范围内。\n";
					}
					else {
						library.returnBook(books[num - 1].id);
						std::cout << "已归还。\n";
					}
				}
			}
			}
		else if (input == "0") {
			std::cout << "欢迎下次使用！\n";
			break;
		}
	}
	std::ofstream outFile("books.dat");
	if (outFile.is_open()) {
		std::vector<Book> books = library.getBooks();
		for (Book book : books) {
			outFile << book.name << "\n" << book.author << "\n" << book.isBorrowed << "\n" << book.addTime << "\n";
		}
	}
	return 0;
}
