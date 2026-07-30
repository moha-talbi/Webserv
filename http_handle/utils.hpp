#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <iostream>
#include <cctype>
#include <vector>
#include <sstream>
#include <iomanip>
#include <sys/stat.h>

char decode_hex(std::string c);
int hexToDecimal(const std::string& hex);

int count_path_portions(std::string source);
std::string path_portion(std::string source, int nb_dir);
std::string sub_path(std::string source, std::string to_erase);
void string_vetcor(std::string& s, std::vector<char> v, int way);
std::string intToHex(int n);
long getFileSize(const std::string& filename);

#endif
