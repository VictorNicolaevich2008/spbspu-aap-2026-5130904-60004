#include "String.hpp"
#include <iostream>

using namespace kibirev;
    
String::String(){
            data_ = new char[len_ + 1]{};
            data_[len_] = '\0';
        }
String::String(const char* str){
            size_t cnt = 0;
            while (str[cnt]){
                cnt++;
            }
            data_ = new char[cnt + 1];
            for (size_t i = 0; i < cnt + 1; i++){
                data_[i] = str[i];
            }
            len_ = cnt;

        }
String::String(const String& s){
            this->len_ = s.len_;
            data_ = new char[len_ + 1];
            for (size_t i = 0; i < len_ + 1; i++){
                data_[i] = s.data_[i];
            }
        }
String& String::operator=(const String& s){
            size_t len_tmp = s.len_;
            char * data_tmp = new char[len_tmp + 1];
            for (size_t i = 0; i < len_tmp + 1; i++){
                data_tmp[i] = s.data_[i];
            }
            delete[] this->data_;
            this->data_ = data_tmp;
            this->len_ = len_tmp;
            return *this;
        }
String::String(String&& s) noexcept {
            std::swap(data_, s.data_);
            std::swap(len_, s.len_);
        }
String String::operator=(String&& s) noexcept{
            if (this == &s){
                return *this;
            }
            delete[] data_;
            this->data_ = s.data_;
            this->len_ = s.len_;
            s.data_ = nullptr;
            s.len_ = 0;
            return *this;
        }
String& String::add(size_t position, const char * symbols){
            size_t cnt = 0;
            while (symbols[cnt]){
                cnt++;
            }
            char * data_tmp = new char[len_ + cnt + 1];
            for (size_t i = 0; i < position; i++){
                data_tmp[i] = data_[i];
            }
            for (size_t i = 0; i < cnt + 1; i++){
                data_tmp[position + i] = symbols[i];
            }
            for (size_t i = position; i < len_ + 1; i++){
                data_tmp[i + cnt] = data_[i];
            }
            delete[] data_;
            data_ = data_tmp;
            len_ = len_ + cnt ;
            return *this;
        }
String& String::delet(size_t pos) {
            if (pos >= len_) throw std::out_of_range("Вне строки");
            char * tmp_data = new char[len_];
            for (size_t i = 0; i < pos; i++){
                tmp_data[i] = data_[i];
            }
            for (size_t i = pos + 1; i < len_ + 1; i++){
                tmp_data[i - 1] = data_[i];
            }
            delete[] data_;
            data_ = tmp_data;
            len_--;
            return *this;
        }
const char* String::c_str() const
        {
            return data_ ? data_ : ""; 
        }
const char* String::data() const
        {
            return c_str();
        }
        char& String::operator[](size_t value){
            if (value < len_){
            return data_[value];
            } else {throw std::out_of_range("Вне массива");}
            return *data_;
        }
        char String::operator[](int value) const{
            if (value < len_){
            return data_[value];
            } else {throw std::out_of_range("Вне массива");}
            return *data_;
        }
std::ostream& kibirev::operator<<(std::ostream& out, const String &s){
            for (size_t i = 0; s.c_str()[i] != '\0'; i++){
                out << s.c_str()[i];
            }
            return out;
        }
bool String::operator==(const String& other) const{
            for (size_t i = 0; i < len_; i++){
                for (size_t j = 0; j < other.len_; j++){
                    if (data_[i] == other.data_[j]){
                        return true;
                    }
                }
            }
            return false;
        }
std::istream& kibirev::operator>>(std::istream& in, String& s){
            char buffer[256];
            if (in >> buffer){
                size_t cnt = 0;
                while (buffer[cnt]){
                    cnt++;
                }
                char * data_tmp = new char[cnt + 1];
                for (size_t i = 0; i < cnt + 1; i++){
                    data_tmp[i] = buffer[i];
                }
                s.setData(data_tmp);
                s.setLen(cnt);
            }
            return in;
        }
void String::setData(char* arr)
{
    delete[] data_;
    data_ = arr;
}
void String::setLen(size_t nm)
{
    len_ = nm;
}
char* String::getData()
{
    return data_;
}
size_t String::getLen()
{
    return len_;
}
String::~String()
        {
            delete[] data_;
        }
