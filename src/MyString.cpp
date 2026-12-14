#include "MyString.h"

#include <cctype>
#include <climits>
#include <cstring>

MyString::MyString()
{
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}

MyString::MyString(const MyString& other) : MyString()
{
    insert(0, other.c_str());
}

MyString::MyString(MyString&& other) : data_(other.data_), size_(other.size_), capacity_(other.capacity_)
{
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

MyString::MyString(const char* str) : MyString()
{
    insert(0, str);
}

MyString::MyString(const std::string& str) : MyString()
{
    insert(0, str);
}

MyString::MyString(const char* str, int count) : MyString()
{
    insert(0, str, count);
}

MyString::MyString(const std::string& str, int count) : MyString()
{
    insert(0, str, count);
}

MyString::MyString(const MyString& str, int count) : MyString()
{
    insert(0, str, count);
}

MyString::MyString(int count, char ch) : MyString()
{
    if (count < 0)
    {
        throw std::invalid_argument("MyString: count must not be negative");
    }
    if (count > 0)
    {
        data_ = new char[count + 1];
        std::memset(data_, ch, count);
        data_[count] = '\0';
        size_ = count;
        capacity_ = count + 1;
    }
}

MyString::MyString(int number) : MyString()
{
    insert(0, std::to_string(number));
}

MyString::MyString(float number) : MyString()
{
    insert(0, std::to_string(number));
}

MyString::MyString(double number) : MyString()
{
    insert(0, std::to_string(number));
}

MyString::~MyString()
{
    delete[] data_;
}

MyString& MyString::operator=(const MyString& other)
{
    return operator=(other.c_str());
}

MyString& MyString::operator=(MyString&& other)
{
    if (this != &other)
    {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

MyString& MyString::operator=(const char* str)
{
    return replace(0, size_, str);
}

MyString& MyString::operator=(const std::string& str)
{
    return operator=(str.c_str());
}

MyString& MyString::operator=(char ch)
{
    char text[] = {ch, '\0'};
    return operator=(text);
}

void MyString::clear()
{
    size_ = 0;
    if (data_ != nullptr)
    {
        data_[0] = '\0';
    }
}

void MyString::shrink_to_fit()
{
    int fit_capacity = (size_ > 0) ? size_ + 1 : 0;
    if (capacity_ == fit_capacity)
    {
        return;
    }
    char* new_data = nullptr;
    if (size_ > 0)
    {
        new_data = new char[fit_capacity];
        std::memcpy(new_data, data_, fit_capacity);
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = fit_capacity;
}

const char* MyString::c_str() const
{
    return (data_ != nullptr) ? data_ : "";
}

int MyString::size() const
{
    return size_;
}

int MyString::length() const
{
    return size();
}

int MyString::capacity() const
{
    return capacity_;
}

bool MyString::empty() const
{
    return size_ == 0;
}

MyString& MyString::insert(int index, int count, char ch)
{
    return insert(index, MyString(count, ch));
}

MyString& MyString::insert(int index, const char* str)
{
    return replace(index, 0, str);
}

MyString& MyString::insert(int index, const std::string& str)
{
    return insert(index, str.c_str());
}

MyString& MyString::insert(int index, const MyString& str)
{
    return insert(index, str.c_str());
}

MyString& MyString::insert(int index, const char* str, int count)
{
    return replace(index, 0, str, count);
}

MyString& MyString::insert(int index, const std::string& str, int count)
{
    return insert(index, str.c_str(), count);
}

MyString& MyString::insert(int index, const MyString& str, int count)
{
    return insert(index, str.c_str(), count);
}

MyString& MyString::insert(int index, const char* str, int s_index, int count)
{
    return replace(index, 0, str, s_index, count);
}

MyString& MyString::insert(int index, const std::string& str, int s_index, int count)
{
    return insert(index, str.c_str(), s_index, count);
}

MyString& MyString::insert(int index, const MyString& str, int s_index, int count)
{
    return insert(index, str.c_str(), s_index, count);
}

MyString& MyString::append(int count, char ch)
{
    return insert(size_, count, ch);
}

MyString& MyString::append(const char* str)
{
    return insert(size_, str);
}

MyString& MyString::append(const std::string& str)
{
    return insert(size_, str);
}

MyString& MyString::append(const MyString& str)
{
    return insert(size_, str);
}

MyString& MyString::append(const char* str, int count)
{
    return insert(size_, str, count);
}

MyString& MyString::append(const std::string& str, int count)
{
    return insert(size_, str, count);
}

MyString& MyString::append(const MyString& str, int count)
{
    return insert(size_, str, count);
}

MyString& MyString::append(const char* str, int s_index, int count)
{
    return insert(size_, str, s_index, count);
}

MyString& MyString::append(const std::string& str, int s_index, int count)
{
    return insert(size_, str, s_index, count);
}

MyString& MyString::append(const MyString& str, int s_index, int count)
{
    return insert(size_, str, s_index, count);
}

MyString& MyString::erase(int index, int count)
{
    return replace(index, count, "");
}

MyString& MyString::replace(int index, int count, const char* str)
{
    return replace(index, count, str, 0, std::strlen(str));
}

MyString& MyString::replace(int index, int count, const std::string& str)
{
    return replace(index, count, str.c_str());
}

MyString& MyString::replace(int index, int count, const MyString& str)
{
    return replace(index, count, str.c_str());
}

MyString& MyString::replace(int index, int count, const char* str, int s_count)
{
    return replace(index, count, str, 0, s_count);
}

MyString& MyString::replace(int index, int count, const std::string& str, int s_count)
{
    return replace(index, count, str.c_str(), s_count);
}

MyString& MyString::replace(int index, int count, const MyString& str, int s_count)
{
    return replace(index, count, str.c_str(), s_count);
}

MyString& MyString::replace(int index, int count, const char* str, int s_index, int s_count)
{
    int source_length = std::strlen(str);
    if (index < 0 || index > size_ || s_index < 0 || s_index > source_length)
    {
        throw std::out_of_range("MyString: index is out of range");
    }
    if (count < 0 || s_count < 0)
    {
        throw std::invalid_argument("MyString: count must not be negative");
    }
    int erased = (count < size_ - index) ? count : size_ - index;
    int inserted = (s_count < source_length - s_index) ? s_count : source_length - s_index;
    int new_size = size_ - erased + inserted;
    int new_capacity = (new_size + 1 > capacity_) ? new_size + 1 : capacity_;

    char* new_data = new char[new_capacity];
    std::memcpy(new_data, c_str(), index);
    std::memcpy(new_data + index, str + s_index, inserted);
    std::memcpy(new_data + index + inserted, c_str() + index + erased, size_ - index - erased + 1);

    delete[] data_;
    data_ = new_data;
    size_ = new_size;
    capacity_ = new_capacity;
    return *this;
}

MyString& MyString::replace(int index, int count, const std::string& str, int s_index, int s_count)
{
    return replace(index, count, str.c_str(), s_index, s_count);
}

MyString& MyString::replace(int index, int count, const MyString& str, int s_index, int s_count)
{
    return replace(index, count, str.c_str(), s_index, s_count);
}

MyString MyString::substr(int index) const
{
    return substr(index, size_);
}

MyString MyString::substr(int index, int count) const
{
    if (index < 0 || index > size_)
    {
        throw std::out_of_range("MyString: index is out of range");
    }
    return MyString(c_str() + index, count);
}

MyString MyString::operator+(const char* str) const
{
    MyString result(*this);
    result.append(str);
    return result;
}

MyString MyString::operator+(const std::string& str) const
{
    return *this + str.c_str();
}

MyString MyString::operator+(const MyString& str) const
{
    return *this + str.c_str();
}

MyString& MyString::operator+=(const char* str)
{
    return append(str);
}

MyString& MyString::operator+=(const std::string& str)
{
    return append(str);
}

MyString& MyString::operator+=(const MyString& str)
{
    return append(str);
}

char& MyString::operator[](int index)
{
    return at(index);
}

const char& MyString::operator[](int index) const
{
    return at(index);
}

char& MyString::at(int index)
{
    CheckIndex(index);
    return data_[index];
}

const char& MyString::at(int index) const
{
    CheckIndex(index);
    return data_[index];
}

int MyString::compare(const MyString& other) const
{
    int difference = std::strcmp(c_str(), other.c_str());
    if (difference < 0)
    {
        return -1;
    }
    return (difference > 0) ? 1 : 0;
}

bool operator==(const MyString& left, const MyString& right)
{
    return left.compare(right) == 0;
}

bool operator!=(const MyString& left, const MyString& right)
{
    return left.compare(right) != 0;
}

bool operator<(const MyString& left, const MyString& right)
{
    return left.compare(right) < 0;
}

bool operator>(const MyString& left, const MyString& right)
{
    return left.compare(right) > 0;
}

bool operator<=(const MyString& left, const MyString& right)
{
    return left.compare(right) <= 0;
}

bool operator>=(const MyString& left, const MyString& right)
{
    return left.compare(right) >= 0;
}

int MyString::find(const char* str) const
{
    return find(str, 0);
}

int MyString::find(const std::string& str) const
{
    return find(str.c_str(), 0);
}

int MyString::find(const MyString& str) const
{
    return find(str.c_str(), 0);
}

int MyString::find(const char* str, int index) const
{
    if (index < 0 || index > size_)
    {
        throw std::out_of_range("MyString: index is out of range");
    }
    int length = std::strlen(str);
    if (length == 0)
    {
        return index;
    }
    if (length > size_ - index)
    {
        return -1;
    }

    const int alphabet_size = 256;
    int states = length + 1;
    int* transitions = new int[states * alphabet_size];
    int* failure = new int[states];
    int* queue = new int[states];

    for (int i = 0; i < states * alphabet_size; ++i)
    {
        transitions[i] = -1;
    }
    for (int state = 0; state < length; ++state)
    {
        transitions[state * alphabet_size + static_cast<unsigned char>(str[state])] = state + 1;
    }

    int head = 0;
    int tail = 0;
    failure[0] = 0;
    for (int ch = 0; ch < alphabet_size; ++ch)
    {
        int next = transitions[ch];
        if (next == -1)
        {
            transitions[ch] = 0;
        }
        else
        {
            failure[next] = 0;
            queue[tail] = next;
            ++tail;
        }
    }
    while (head < tail)
    {
        int state = queue[head];
        ++head;
        for (int ch = 0; ch < alphabet_size; ++ch)
        {
            int next = transitions[state * alphabet_size + ch];
            int fallback = transitions[failure[state] * alphabet_size + ch];
            if (next == -1)
            {
                transitions[state * alphabet_size + ch] = fallback;
            }
            else
            {
                failure[next] = fallback;
                queue[tail] = next;
                ++tail;
            }
        }
    }

    int found = -1;
    int state = 0;
    for (int i = index; i < size_ && found < 0; ++i)
    {
        state = transitions[state * alphabet_size + static_cast<unsigned char>(data_[i])];
        if (state == length)
        {
            found = i + 1 - length;
        }
    }
    delete[] queue;
    delete[] failure;
    delete[] transitions;
    return found;
}

int MyString::find(const std::string& str, int index) const
{
    return find(str.c_str(), index);
}

int MyString::find(const MyString& str, int index) const
{
    return find(str.c_str(), index);
}

void MyString::TrimSpaces(int& first, int& last) const
{
    first = 0;
    last = size_;
    while (first < last && std::isspace(static_cast<unsigned char>(data_[first])))
    {
        ++first;
    }
    while (last > first && std::isspace(static_cast<unsigned char>(data_[last - 1])))
    {
        --last;
    }
}

int MyString::to_int() const
{
    int i;
    int last;
    TrimSpaces(i, last);
    bool negative = false;
    if (i < last && (data_[i] == '-' || data_[i] == '+'))
    {
        negative = (data_[i] == '-');
        ++i;
    }
    if (i == last)
    {
        throw MyStringConversionError("MyString: the string is not a valid int");
    }
    long long value = 0;
    for (; i < last; ++i)
    {
        if (data_[i] < '0' || data_[i] > '9')
        {
            throw MyStringConversionError("MyString: the string is not a valid int");
        }
        value = value * 10 + (data_[i] - '0');
        if (value > 2147483648LL)
        {
            throw MyStringConversionError("MyString: the number does not fit into int");
        }
    }
    if (negative)
    {
        value = -value;
    }
    if (value > INT_MAX || value < INT_MIN)
    {
        throw MyStringConversionError("MyString: the number does not fit into int");
    }
    return value;
}

float MyString::to_float() const
{
    int i;
    int last;
    TrimSpaces(i, last);
    bool negative = false;
    if (i < last && (data_[i] == '-' || data_[i] == '+'))
    {
        negative = (data_[i] == '-');
        ++i;
    }
    double value = 0;
    double divisor = 1;
    bool has_dot = false;
    bool has_digit = false;
    for (; i < last; ++i)
    {
        if (data_[i] == '.' && !has_dot)
        {
            has_dot = true;
        }
        else if (data_[i] >= '0' && data_[i] <= '9')
        {
            value = value * 10 + (data_[i] - '0');
            has_digit = true;
            if (has_dot)
            {
                divisor *= 10;
            }
        }
        else
        {
            throw MyStringConversionError("MyString: the string is not a valid float");
        }
    }
    if (!has_digit)
    {
        throw MyStringConversionError("MyString: the string is not a valid float");
    }
    value = value / divisor;
    return negative ? -value : value;
}

MyString::iterator MyString::begin()
{
    return data_;
}

MyString::iterator MyString::end()
{
    return data_ + size_;
}

MyString::const_iterator MyString::cbegin() const
{
    return data_;
}

MyString::const_iterator MyString::cend() const
{
    return data_ + size_;
}

MyString::reverse_iterator MyString::rbegin()
{
    return reverse_iterator(data_ + size_);
}

MyString::reverse_iterator MyString::rend()
{
    return reverse_iterator(data_);
}

MyString::const_reverse_iterator MyString::rcbegin() const
{
    return const_reverse_iterator(data_ + size_);
}

MyString::const_reverse_iterator MyString::rcend() const
{
    return const_reverse_iterator(data_);
}

MyString& MyString::insert(const_iterator position, int count, char ch)
{
    return insert(ToIndex(position), count, ch);
}

MyString& MyString::insert(const_iterator position, const char* str)
{
    return insert(ToIndex(position), str);
}

MyString& MyString::insert(const_iterator position, const std::string& str)
{
    return insert(ToIndex(position), str);
}

MyString& MyString::insert(const_iterator position, const MyString& str)
{
    return insert(ToIndex(position), str);
}

MyString& MyString::insert(const_iterator position, const char* str, int count)
{
    return insert(ToIndex(position), str, count);
}

MyString& MyString::insert(const_iterator position, const std::string& str, int count)
{
    return insert(ToIndex(position), str, count);
}

MyString& MyString::insert(const_iterator position, const MyString& str, int count)
{
    return insert(ToIndex(position), str, count);
}

MyString& MyString::insert(const_iterator position, const char* str, int s_index, int count)
{
    return insert(ToIndex(position), str, s_index, count);
}

MyString& MyString::insert(const_iterator position, const std::string& str, int s_index, int count)
{
    return insert(ToIndex(position), str, s_index, count);
}

MyString& MyString::insert(const_iterator position, const MyString& str, int s_index, int count)
{
    return insert(ToIndex(position), str, s_index, count);
}

MyString& MyString::erase(const_iterator position, int count)
{
    return erase(ToIndex(position), count);
}

MyString& MyString::replace(const_iterator position, int count, const char* str)
{
    return replace(ToIndex(position), count, str);
}

MyString& MyString::replace(const_iterator position, int count, const std::string& str)
{
    return replace(ToIndex(position), count, str);
}

MyString& MyString::replace(const_iterator position, int count, const MyString& str)
{
    return replace(ToIndex(position), count, str);
}

MyString& MyString::replace(const_iterator position, int count, const char* str, int s_count)
{
    return replace(ToIndex(position), count, str, s_count);
}

MyString& MyString::replace(const_iterator position, int count, const std::string& str, int s_count)
{
    return replace(ToIndex(position), count, str, s_count);
}

MyString& MyString::replace(const_iterator position, int count, const MyString& str, int s_count)
{
    return replace(ToIndex(position), count, str, s_count);
}

MyString& MyString::replace(const_iterator position, int count, const char* str, int s_index, int s_count)
{
    return replace(ToIndex(position), count, str, s_index, s_count);
}

MyString& MyString::replace(const_iterator position, int count, const std::string& str, int s_index, int s_count)
{
    return replace(ToIndex(position), count, str, s_index, s_count);
}

MyString& MyString::replace(const_iterator position, int count, const MyString& str, int s_index, int s_count)
{
    return replace(ToIndex(position), count, str, s_index, s_count);
}

MyString MyString::substr(const_iterator position) const
{
    return substr(ToIndex(position));
}

MyString MyString::substr(const_iterator position, int count) const
{
    return substr(ToIndex(position), count);
}

MyString::const_iterator MyString::find(const char* str, const_iterator position) const
{
    int index = find(str, ToIndex(position));
    return (index < 0) ? cend() : cbegin() + index;
}

MyString::const_iterator MyString::find(const std::string& str, const_iterator position) const
{
    return find(str.c_str(), position);
}

MyString::const_iterator MyString::find(const MyString& str, const_iterator position) const
{
    return find(str.c_str(), position);
}

void MyString::CheckIndex(int index) const
{
    if (index < 0 || index >= size_)
    {
        throw std::out_of_range("MyString: index is out of range");
    }
}

int MyString::ToIndex(const_iterator position) const
{
    if (position < data_ || position > data_ + size_)
    {
        throw std::out_of_range("MyString: the iterator does not belong to this string");
    }
    return position - data_;
}

std::ostream& operator<<(std::ostream& stream, const MyString& str)
{
    return stream << str.c_str();
}

std::istream& operator>>(std::istream& stream, MyString& str)
{
    std::string word;
    if (stream >> word)
    {
        str = word;
    }
    return stream;
}
