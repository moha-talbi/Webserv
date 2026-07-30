#include "utils.hpp"

int hexToDecimal(const std::string& hex)
{
    int decimal = 0;
    int base = 1; // 16^0

    for (int i = hex.length() - 1; i >= 0; --i) {
        char ch = std::toupper(hex[i]); // make it uppercase for uniformity

        int value;
        if (ch >= '0' && ch <= '9')
            value = ch - '0';
        else if (ch >= 'A' && ch <= 'F')
            value = ch - 'A' + 10;
        else
            return -1;

        decimal += value * base;
        base *= 16;
    }

    return decimal;
}


char decode_hex(std::string c)
{
    int r = hexToDecimal(c);
    if (r == -1)
        return 0;
    return r;
}


// check isLocation utils

int count_path_portions(std::string source)
{
    // that count the url directories
    size_t pos;
    int count = 0;
    // skip the root /
    for(size_t i = 1; i < source.length(); i++){
        pos = source.find_first_of('/', i);

        if(pos == source.length() - 1)
            break;
        count++;
        if(pos == std::string::npos)
            break;
        i = pos + 1;
    }
    return count;
}

std::string path_portion(std::string source, int nb_dir)
{
    std::string res;
    size_t pos;
    int id = 0;
    if(source.empty())
        return "";

    res += source[id++];
    for(int i = 0; i < nb_dir; i++){
        pos = source.find('/', id);
        res += (pos == source.length() - 1 ? source.substr(id, pos - 1) : source.substr(id, pos));
        if(pos == std::string::npos)
            break;
        id = pos + 1;
    }
    return res;
}

std::string sub_path(std::string source, std::string to_erase)
{
    std::string::size_type pos;
    pos = source.find(to_erase);
    
    if(pos == std::string::npos)
        return "";

    pos += to_erase.length();
    return source.substr(pos);
}

std::string intToHex(int n)
{
    std::stringstream ss;
    ss << std::hex << std::uppercase << n; // hex + uppercase A-F
    return ss.str();
}

long getFileSize(const std::string& filename)
{
    struct stat st;
    if (stat(filename.c_str(), &st) == 0)
        return st.st_size;
    return -1; // error
}