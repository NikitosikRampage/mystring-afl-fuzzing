#ifndef _MYSTRING_H_
#define _MYSTRING_H_

#include <iostream>
#include <stdexcept>
#include <string>

#if defined(MYSTRING_EXPORT)
#define MYSTRING_API __declspec(dllexport)
#elif defined(MYSTRING_IMPORT)
#define MYSTRING_API __declspec(dllimport)
#else
#define MYSTRING_API
#endif

class MyStringConversionError : public std::invalid_argument
{
public:
    MyStringConversionError(const char* message) : std::invalid_argument(message)
    {
    }
};

class MyStringReverseIterator
{
public:
    MyStringReverseIterator(char* base) : base_(base)
    {
    }

    char& operator*()
    {
        return *(base_ - 1);
    }

    MyStringReverseIterator& operator++()
    {
        --base_;
        return *this;
    }

    bool operator==(MyStringReverseIterator other)
    {
        return base_ == other.base_;
    }

    bool operator!=(MyStringReverseIterator other)
    {
        return base_ != other.base_;
    }

private:
    char* base_;
};

class MyStringConstReverseIterator
{
public:
    MyStringConstReverseIterator(const char* base) : base_(base)
    {
    }

    const char& operator*()
    {
        return *(base_ - 1);
    }

    MyStringConstReverseIterator& operator++()
    {
        --base_;
        return *this;
    }

    bool operator==(MyStringConstReverseIterator other)
    {
        return base_ == other.base_;
    }

    bool operator!=(MyStringConstReverseIterator other)
    {
        return base_ != other.base_;
    }

private:
    const char* base_;
};

class MYSTRING_API MyString
{
public:
    typedef char* iterator;
    typedef const char* const_iterator;
    typedef MyStringReverseIterator reverse_iterator;
    typedef MyStringConstReverseIterator const_reverse_iterator;

    MyString();
    MyString(const MyString& other);
    MyString(MyString&& other);
    MyString(const char* str);
    MyString(const std::string& str);
    MyString(const char* str, int count);
    MyString(const std::string& str, int count);
    MyString(const MyString& str, int count);
    MyString(int count, char ch);
    MyString(int number);
    MyString(float number);
    MyString(double number);
    ~MyString();

    MyString& operator=(const MyString& other);
    MyString& operator=(MyString&& other);
    MyString& operator=(const char* str);
    MyString& operator=(const std::string& str);
    MyString& operator=(char ch);

    void clear();
    void shrink_to_fit();

    const char* c_str() const;
    int size() const;
    int length() const;
    int capacity() const;
    bool empty() const;

    MyString& insert(int index, int count, char ch);
    MyString& insert(int index, const char* str);
    MyString& insert(int index, const std::string& str);
    MyString& insert(int index, const MyString& str);
    MyString& insert(int index, const char* str, int count);
    MyString& insert(int index, const std::string& str, int count);
    MyString& insert(int index, const MyString& str, int count);
    MyString& insert(int index, const char* str, int s_index, int count);
    MyString& insert(int index, const std::string& str, int s_index, int count);
    MyString& insert(int index, const MyString& str, int s_index, int count);

    MyString& append(int count, char ch);
    MyString& append(const char* str);
    MyString& append(const std::string& str);
    MyString& append(const MyString& str);
    MyString& append(const char* str, int count);
    MyString& append(const std::string& str, int count);
    MyString& append(const MyString& str, int count);
    MyString& append(const char* str, int s_index, int count);
    MyString& append(const std::string& str, int s_index, int count);
    MyString& append(const MyString& str, int s_index, int count);

    MyString& erase(int index, int count);

    MyString& replace(int index, int count, const char* str);
    MyString& replace(int index, int count, const std::string& str);
    MyString& replace(int index, int count, const MyString& str);
    MyString& replace(int index, int count, const char* str, int s_count);
    MyString& replace(int index, int count, const std::string& str, int s_count);
    MyString& replace(int index, int count, const MyString& str, int s_count);
    MyString& replace(int index, int count, const char* str, int s_index, int s_count);
    MyString& replace(int index, int count, const std::string& str, int s_index, int s_count);
    MyString& replace(int index, int count, const MyString& str, int s_index, int s_count);

    MyString substr(int index) const;
    MyString substr(int index, int count) const;

    MyString operator+(const char* str) const;
    MyString operator+(const std::string& str) const;
    MyString operator+(const MyString& str) const;
    MyString& operator+=(const char* str);
    MyString& operator+=(const std::string& str);
    MyString& operator+=(const MyString& str);

    char& operator[](int index);
    const char& operator[](int index) const;
    char& at(int index);
    const char& at(int index) const;

    int compare(const MyString& other) const;

    int find(const char* str) const;
    int find(const std::string& str) const;
    int find(const MyString& str) const;
    int find(const char* str, int index) const;
    int find(const std::string& str, int index) const;
    int find(const MyString& str, int index) const;

    int to_int() const;
    float to_float() const;

    iterator begin();
    iterator end();
    const_iterator cbegin() const;
    const_iterator cend() const;
    reverse_iterator rbegin();
    reverse_iterator rend();
    const_reverse_iterator rcbegin() const;
    const_reverse_iterator rcend() const;

    MyString& insert(const_iterator position, int count, char ch);
    MyString& insert(const_iterator position, const char* str);
    MyString& insert(const_iterator position, const std::string& str);
    MyString& insert(const_iterator position, const MyString& str);
    MyString& insert(const_iterator position, const char* str, int count);
    MyString& insert(const_iterator position, const std::string& str, int count);
    MyString& insert(const_iterator position, const MyString& str, int count);
    MyString& insert(const_iterator position, const char* str, int s_index, int count);
    MyString& insert(const_iterator position, const std::string& str, int s_index, int count);
    MyString& insert(const_iterator position, const MyString& str, int s_index, int count);

    MyString& erase(const_iterator position, int count);

    MyString& replace(const_iterator position, int count, const char* str);
    MyString& replace(const_iterator position, int count, const std::string& str);
    MyString& replace(const_iterator position, int count, const MyString& str);
    MyString& replace(const_iterator position, int count, const char* str, int s_count);
    MyString& replace(const_iterator position, int count, const std::string& str, int s_count);
    MyString& replace(const_iterator position, int count, const MyString& str, int s_count);
    MyString& replace(const_iterator position, int count, const char* str, int s_index, int s_count);
    MyString& replace(const_iterator position, int count, const std::string& str, int s_index, int s_count);
    MyString& replace(const_iterator position, int count, const MyString& str, int s_index, int s_count);

    MyString substr(const_iterator position) const;
    MyString substr(const_iterator position, int count) const;

    const_iterator find(const char* str, const_iterator position) const;
    const_iterator find(const std::string& str, const_iterator position) const;
    const_iterator find(const MyString& str, const_iterator position) const;

private:
    void CheckIndex(int index) const;
    void TrimSpaces(int& first, int& last) const;
    int ToIndex(const_iterator position) const;

    char* data_;
    int size_;
    int capacity_;
};

MYSTRING_API bool operator==(const MyString& left, const MyString& right);
MYSTRING_API bool operator!=(const MyString& left, const MyString& right);
MYSTRING_API bool operator<(const MyString& left, const MyString& right);
MYSTRING_API bool operator>(const MyString& left, const MyString& right);
MYSTRING_API bool operator<=(const MyString& left, const MyString& right);
MYSTRING_API bool operator>=(const MyString& left, const MyString& right);

MYSTRING_API std::ostream& operator<<(std::ostream& stream, const MyString& str);
MYSTRING_API std::istream& operator>>(std::istream& stream, MyString& str);

#endif // _MYSTRING_H_
