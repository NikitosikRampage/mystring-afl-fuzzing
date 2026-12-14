#include "MyString.h"

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <new>
#include <string>
#include <utility>

static int fail_after = -1;

void* operator new[](std::size_t size)
{
    if (fail_after == 0)
    {
        fail_after = -1;
        throw std::bad_alloc();
    }
    if (fail_after > 0)
    {
        --fail_after;
    }
    return std::malloc(size);
}

void operator delete[](void* pointer) noexcept
{
    std::free(pointer);
}

void operator delete[](void* pointer, std::size_t) noexcept
{
    std::free(pointer);
}

static std::string data;
static std::size_t read_position = 0;

static int next_byte()
{
    return (read_position < data.size()) ? static_cast<unsigned char>(data[read_position++]) : 0;
}

static int next_number()
{
    return next_byte() % 24 - 3;
}

static std::string next_text()
{
    std::string text;
    int length = next_byte() % 17;
    for (int i = 0; i < length; ++i)
    {
        char ch = static_cast<char>(next_byte());
        text += (ch == '\0') ? 'a' : ch;
    }
    return text;
}

static void check_invariants(const MyString& str)
{
    bool wrong_size = str.size() < 0 || (str.size() > 0 && str.size() >= str.capacity());
    bool wrong_text = std::strlen(str.c_str()) != static_cast<std::size_t>(str.size());
    if (wrong_size || wrong_text || str.length() != str.size() || str.empty() != (str.size() == 0))
    {
        std::abort();
    }
}

static void run_operation(MyString& s, MyString& t)
{
    int operation = next_byte() % 53;
    int index = next_number();
    int a = next_number();
    int b = next_number();
    std::string text = next_text();
    MyString other(text);
    int kind = next_byte() % 3;
    int offset = next_number();
    MyString::const_iterator base = (kind == 0) ? t.cbegin() : s.cbegin();
    MyString::const_iterator position = (base == nullptr) ? base : base + offset;
    switch (operation)
    {
    case 0:
        switch (kind)
        {
        case 0: s = MyString(text.c_str()); break;
        case 1: s = MyString(text); break;
        default: s = MyString(other); break;
        }
        break;
    case 1:
        switch (kind)
        {
        case 0: s = MyString(text.c_str(), a); break;
        case 1: s = MyString(text, a); break;
        default: s = MyString(other, a); break;
        }
        break;
    case 2:
        s = MyString(a, static_cast<char>(b + 'a'));
        break;
    case 3:
        switch (kind)
        {
        case 0: s = MyString(a * 1000003); break;
        case 1: s = MyString(static_cast<float>(a) / 8); break;
        default: s = MyString(static_cast<double>(b) / 16); break;
        }
        break;
    case 4:
        switch (kind)
        {
        case 0: s = t; break;
        case 1: s = MyString(t); break;
        default: s = MyString(std::move(t)); t = MyString(text); break;
        }
        break;
    case 5:
        switch (kind)
        {
        case 0: s = text.c_str(); break;
        case 1: s = text; break;
        default: s = static_cast<char>(a + 'a'); break;
        }
        break;
    case 6:
        s = std::move(other);
        break;
    case 7:
        s.clear();
        break;
    case 8:
        s.shrink_to_fit();
        break;
    case 9:
        t = MyString(text);
        break;
    case 10:
        switch (kind)
        {
        case 0: s.insert(index, a, static_cast<char>(b + 'a')); break;
        case 1: s.insert(index, text.c_str()); break;
        default: s.insert(index, text); break;
        }
        break;
    case 11:
        switch (kind)
        {
        case 0: s.insert(index, other); break;
        case 1: s.insert(index, text.c_str(), a); break;
        default: s.insert(index, text, a); break;
        }
        break;
    case 12:
        switch (kind)
        {
        case 0: s.insert(index, other, a); break;
        case 1: s.insert(index, text.c_str(), a, b); break;
        default: s.insert(index, text, a, b); break;
        }
        break;
    case 13:
        s.insert(index, other, a, b);
        break;
    case 14:
        switch (kind)
        {
        case 0: s.append(a, static_cast<char>(b + 'a')); break;
        case 1: s.append(text.c_str()); break;
        default: s.append(text); break;
        }
        break;
    case 15:
        switch (kind)
        {
        case 0: s.append(other); break;
        case 1: s.append(text.c_str(), a); break;
        default: s.append(text, a); break;
        }
        break;
    case 16:
        switch (kind)
        {
        case 0: s.append(other, a); break;
        case 1: s.append(text.c_str(), a, b); break;
        default: s.append(text, a, b); break;
        }
        break;
    case 17:
        s.append(other, a, b);
        break;
    case 18:
        s.erase(index, a);
        break;
    case 19:
        switch (kind)
        {
        case 0: s.replace(index, a, text.c_str()); break;
        case 1: s.replace(index, a, text); break;
        default: s.replace(index, a, other); break;
        }
        break;
    case 20:
        switch (kind)
        {
        case 0: s.replace(index, a, text.c_str(), b); break;
        case 1: s.replace(index, a, text, b); break;
        default: s.replace(index, a, other, b); break;
        }
        break;
    case 21:
        switch (kind)
        {
        case 0: s.replace(index, a, text.c_str(), b, offset); break;
        case 1: s.replace(index, a, text, b, offset); break;
        default: s.replace(index, a, other, b, offset); break;
        }
        break;
    case 22:
        s = s.substr(index);
        break;
    case 23:
        s = s.substr(index, a);
        break;
    case 24:
        switch (kind)
        {
        case 0: s = s + text.c_str(); break;
        case 1: s = s + text; break;
        default: s = s + other; break;
        }
        break;
    case 25:
        switch (kind)
        {
        case 0: s += text.c_str(); break;
        case 1: s += text; break;
        default: s += other; break;
        }
        break;
    case 26:
        s[index] = static_cast<char>(a + 'a');
        break;
    case 27:
        s.at(index) = static_cast<char>(a + 'a');
        break;
    case 28:
    {
        const MyString& constant = s;
        char first = constant[index];
        char second = constant.at(a);
        if (first == '\0' || second == '\0')
        {
            std::abort();
        }
        break;
    }
    case 29:
    {
        bool results[] = {s == other, s != other, s < other, s > other, s <= other, s >= other};
        if (s.compare(other) != (results[2] ? -1 : (results[3] ? 1 : 0)) || results[0] == results[1])
        {
            std::abort();
        }
        break;
    }
    case 30:
        switch (kind)
        {
        case 0: index = s.find(text.c_str()); break;
        case 1: index = s.find(text); break;
        default: index = s.find(other); break;
        }
        break;
    case 31:
        switch (kind)
        {
        case 0: index = s.find(text.c_str(), a); break;
        case 1: index = s.find(text, a); break;
        default: index = s.find(other, a); break;
        }
        break;
    case 32:
        s = MyString(std::to_string(index));
        index = s.to_int();
        break;
    case 33:
        s = MyString(text);
        s = MyString(std::to_string(a) + "." + std::to_string(b + 3));
        s.to_float();
        break;
    case 34:
        s = MyString(text);
        if (kind == 0)
        {
            s.to_int();
        }
        else
        {
            s.to_float();
        }
        break;
    case 35:
    {
        std::string forward;
        std::string backward;
        for (MyString::iterator it = s.begin(); it != s.end(); ++it)
        {
            forward += *it;
        }
        for (MyString::reverse_iterator it = s.rbegin(); it != s.rend(); ++it)
        {
            backward += *it;
        }
        if (forward.size() != backward.size())
        {
            std::abort();
        }
        break;
    }
    case 36:
    {
        std::string forward;
        std::string backward;
        for (MyString::const_iterator it = s.cbegin(); it != s.cend(); ++it)
        {
            forward += *it;
        }
        for (MyString::const_reverse_iterator it = s.rcbegin(); it != s.rcend(); ++it)
        {
            backward += *it;
        }
        MyString::const_reverse_iterator same = s.rcbegin();
        if (forward.size() != backward.size() || !(same == s.rcbegin()) || same != s.rcbegin())
        {
            std::abort();
        }
        break;
    }
    case 37:
        switch (kind)
        {
        case 0: s.insert(position, a, static_cast<char>(b + 'a')); break;
        case 1: s.insert(position, text.c_str()); break;
        default: s.insert(position, text); break;
        }
        break;
    case 38:
        switch (kind)
        {
        case 0: s.insert(position, other); break;
        case 1: s.insert(position, text.c_str(), a); break;
        default: s.insert(position, text, a); break;
        }
        break;
    case 39:
        switch (kind)
        {
        case 0: s.insert(position, other, a); break;
        case 1: s.insert(position, text.c_str(), a, b); break;
        default: s.insert(position, text, a, b); break;
        }
        break;
    case 40:
        s.insert(position, other, a, b);
        break;
    case 41:
        s.erase(position, a);
        break;
    case 42:
        switch (kind)
        {
        case 0: s.replace(position, a, text.c_str()); break;
        case 1: s.replace(position, a, text); break;
        default: s.replace(position, a, other); break;
        }
        break;
    case 43:
        switch (kind)
        {
        case 0: s.replace(position, a, text.c_str(), b); break;
        case 1: s.replace(position, a, text, b); break;
        default: s.replace(position, a, other, b); break;
        }
        break;
    case 44:
        switch (kind)
        {
        case 0: s.replace(position, a, text.c_str(), b, offset); break;
        case 1: s.replace(position, a, text, b, offset); break;
        default: s.replace(position, a, other, b, offset); break;
        }
        break;
    case 45:
        s = (kind == 0) ? s.substr(position) : s.substr(position, a);
        break;
    case 46:
    {
        MyString::const_iterator found;
        switch (kind)
        {
        case 0: found = s.find(text.c_str(), position); break;
        case 1: found = s.find(text, position); break;
        default: found = s.find(other, position); break;
        }
        if (found < s.cbegin() || found > s.cend())
        {
            std::abort();
        }
        break;
    }
    case 47:
    {
        std::ofstream out("fuzz_io.txt");
        out << s << ' ' << other;
        out.close();
        std::ifstream in("fuzz_io.txt");
        in >> t >> s;
        break;
    }
    case 48:
    {
        std::ofstream out("fuzz_io.txt");
        out << text;
        out.close();
        std::ifstream in("fuzz_io.txt");
        in >> s;
        in >> s;
        break;
    }
    case 49:
        std::cout << s << std::endl;
        break;
    case 50:
        s = MyString(text);
        s.insert(0, s);
        s.append(s);
        s.replace(0, a, s);
        s += s;
        break;
    case 51:
        fail_after = (a < 0) ? 0 : a;
        s = s + text.c_str();
        break;
    default:
        s = s;
        t = t;
        break;
    }
}

int main(int argc, char* argv[])
{
    std::ifstream input(argc > 1 ? argv[1] : "/dev/stdin", std::ios::binary);
    data.assign(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
    MyString s;
    MyString t;
    while (read_position < data.size())
    {
        try
        {
            run_operation(s, t);
        }
        catch (const std::out_of_range&)
        {
        }
        catch (const std::invalid_argument&)
        {
        }
        catch (const std::bad_alloc&)
        {
        }
        fail_after = -1;
        check_invariants(s);
        check_invariants(t);
    }
    return 0;
}
