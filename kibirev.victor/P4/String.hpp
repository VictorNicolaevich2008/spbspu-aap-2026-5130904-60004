#ifndef STRING_HPP
#define STRING_HPP
#include <iostream>
namespace kibirev
{
    class String{
    private:
        char * data_ = nullptr;
        size_t len_ = 0;
    public:
        String();
        String(const char* str);
        String(const String& s);
        String& operator=(const String& s);
        String(String&& s) noexcept;
        String operator=(String&& s) noexcept;
        String& add(size_t position, const char * symbols);
        String& delet(size_t pos);
        void setData(char*);
        void setLen(size_t);
        char* getData();
        size_t getLen();
        const char* c_str() const;
        const char* data() const;
        char& operator[](size_t value);
        char operator[](int value) const;
        friend std::ostream& operator<<(std::ostream& out, const String &s);
        bool operator==(const String& other) const;
        friend std::istream& operator>>(std::istream& in, String& s);
        ~String();
    };
    std::ostream& operator<<(std::ostream& out, const String &s);
    std::istream& operator>>(std::istream& in, String& s);
}
#endif