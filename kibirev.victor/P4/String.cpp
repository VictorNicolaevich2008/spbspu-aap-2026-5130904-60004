#include "String.hpp"
#include <iostream>
#include <string>

using namespace kibirev;

String::String()
{
  data_ = new char[len_ + 1]{};
  data_[len_] = '\0';
}
String::String(const char *str)
{
  size_t cnt = 0;
  while (str[cnt])
  {
    cnt++;
  }
  data_ = new char[cnt + 1];
  for (size_t i = 0; i < cnt + 1; i++)
  {
    data_[i] = str[i];
  }
  len_ = cnt;
}
String::String(const String &s)
{
  this->len_ = s.len_;
  data_ = new char[len_ + 1];
  for (size_t i = 0; i < len_ + 1; i++)
  {
    data_[i] = s.data_[i];
  }
}
String &String::operator=(const String &s)
{
  const size_t len_tmp = s.len_;
  char *const data_tmp = new char[len_tmp + 1];
  for (size_t i = 0; i < len_tmp + 1; i++)
  {
    data_tmp[i] = s.data_[i];
  }
  delete[] this->data_;
  this->data_ = data_tmp;
  this->len_ = len_tmp;
  return *this;
}
String::String(String &&s) noexcept
{
  std::swap(data_, s.data_);
  std::swap(len_, s.len_);
}
String String::operator=(String &&s) noexcept
{
  if (this == &s)
  {
    return *this;
  }
  delete[] data_;
  this->data_ = s.data_;
  this->len_ = s.len_;
  s.data_ = nullptr;
  s.len_ = 0;
  return *this;
}
String &String::add(size_t position, const char *symbols)
{
  size_t cnt = 0;
  while (symbols[cnt])
  {
    cnt++;
  }
  char *const data_tmp = new char[len_ + cnt + 1];
  for (size_t i = 0; i < position; i++)
  {
    data_tmp[i] = data_[i];
  }
  for (size_t i = 0; i < cnt + 1; i++)
  {
    data_tmp[position + i] = symbols[i];
  }
  for (size_t i = position; i < len_ + 1; i++)
  {
    data_tmp[i + cnt] = data_[i];
  }
  delete[] data_;
  data_ = data_tmp;
  len_ = len_ + cnt;
  return *this;
}
String &String::delet(size_t pos)
{
  if (pos >= len_)
  {
    throw std::out_of_range("Вне строки");
  }
  char *const tmp_data = new char[len_];
  for (size_t i = 0; i < pos; i++)
  {
    tmp_data[i] = data_[i];
  }
  for (size_t i = pos + 1; i < len_ + 1; i++)
  {
    tmp_data[i - 1] = data_[i];
  }
  delete[] data_;
  data_ = tmp_data;
  len_--;
  return *this;
}
const char *String::cStr() const
{
  return data_ ? data_ : "";
}
const char *String::data() const
{
  return cStr();
}
char &String::operator[](size_t value)
{
  if (value < len_)
  {
    return data_[value];
  }
  else
  {
    throw std::out_of_range("Вне массива");
  }
  return *data_;
}
char String::operator[](size_t value) const
{
  if (value < len_)
  {
    return data_[value];
  }
  else
  {
    throw std::out_of_range("Вне массива");
  }
  return *data_;
}
std::ostream &kibirev::operator<<(std::ostream &out, const String &s)
{
  for (size_t i = 0; s.cStr()[i] != '\0'; i++)
  {
    out << s.cStr()[i];
  }
  return out;
}
bool String::operator==(const String &other) const
{
  if (len_ != other.len_)
  {
    return false;
  }
  for (size_t i = 0; i < len_; i++)
  {
    if (data_[i] != other.data_[i])
    {
      return false;
    }
  }
  return true;
}
std::istream &kibirev::operator>>(std::istream &in, String &s)
{
  std::string value;
  if (std::getline(in, value))
  {
    char *const data_tmp = new char[value.size() + 1];
    for (size_t i = 0; i <= value.size(); i++)
    {
      data_tmp[i] = value.c_str()[i];
    }
    s.setData(data_tmp);
    s.setLen(value.size());
  }
  return in;
}
void String::setData(char *arr)
{
  delete[] data_;
  data_ = arr;
}
void String::setLen(size_t nm)
{
  len_ = nm;
}
char *String::getData()
{
  return data_;
}
size_t String::getLen() const
{
  return len_;
}
String::~String()
{
  delete[] data_;
}
