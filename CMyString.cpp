#include "CMyString.h"
CMyString :: CMyString(const char* str){
    if(str != nullptr){
        int len = CMyStrLen(str);
        m_pData = new char[len + 1];
        m_nLength = len;
        CMyStrCpy(m_pData, str);
    }
    else{
        m_pData = new char[1];
        m_pData[0] = '\0';
        m_nLength = 0;
    }
}

CMyString :: CMyString(const CMyString& other){
    if(other.m_pData != nullptr && other.m_nLength > 0){
        m_nLength = other.m_nLength;
        m_pData = new char[m_nLength + 1];
        for(int i = 0; i < m_nLength; i++){
            m_pData[i] = other.m_pData[i];
        }
        m_pData[m_nLength] = '\0';
    }
}

CMyString :: ~CMyString(){
    if(m_pData != nullptr){
        delete[] m_pData;
        m_pData = nullptr;
    }
    m_nLength = 0;
}

int CMyString :: CMyStrLen(const char* s){
    int len = 0;
    while(s[len] != '\0') len++;
    return len;
}

void CMyString :: CMyStrCpy(char* dest, const char* src){
    int i = 0;
    while(src[i] != '\0'){
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int CMyString :: CMyStrCmp(const char* s1, const char* s2){
    int i = 0;
    while(s1[i] != '\0' && s2[i] != '\0'){
        if(s1[i] != s2[i]){
            return s1[i] - s2[i];
        }
        i++;
    }
    return s1[i] - s2[i];
}

void CMyString :: CMyStrCat(char* dest, const char* src){
    int i = 0;
    while(dest[i] != '\0'){
        i++;
    }
    int j = 0;
    while(src[j] != '\0'){
        dest[i] = src[j];
        i++;
        j++;
    }
    dest[i] = '\0';
}

CMyString CMyString :: IntToMyString(int value){
    if(value == 0) return CMyString("0");
    bool isNegative = (value < 0);
    if(isNegative) value = - value;

    CMyString digits("0123456789");
    CMyString result("");
    while(value > 0){
        int digit = value % 10;
        result = digits.SubString(digit, 1) + result;
        value /= 10;
    }

    if(isNegative){
        result = CMyString("-") + result;
    }
    return result;
}

int CMyString :: MyStringToInt(const CMyString& str){
    CMyString trimmed = str.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("Empty string");
    }

    int start = 0;
    bool isNegative = false;
    if(trimmed[0] == '-'){
        isNegative = true;
        start = 1;
    }
    else if(trimmed[0] == '+'){
        start = 1;
    }

    if(start >= trimmed.Length()){
        throw invalid_argument("Invalid Format");
    }

    int result = 0;
    for(int i = start; i < trimmed.Length(); i++){
        char ch = trimmed[i];
        if(ch < '0' || ch > '9'){
            throw invalid_argument("It's not number");
        }
        result = result*10 + (ch-'0');
    }
    return isNegative ? -result : result;
}

CMyString  CMyString :: DoubleToMyString(double value){
    bool isNegative = (value < 0.0);
    if(isNegative) value = -value;
    
    long long inPart = static_cast<long long>(1e-9);
    double frac = value - static_cast<double>(inPart);
}

double CMyString :: MyStringtoDouble(const CMyString& str){
    CMyString trimmed = str.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("Empty string");
    }

    int start = 0;
    bool isNegative = false;
    if(trimmed[0] == '-'){
        isNegative = true;
        start = 1;
    }
    else if(trimmed[0] == '+') start = 1;

    if(start >= trimmed.Length()){
        throw invalid_argument("Invalid number");
    }

    double result = 0.0;
    double divisor = 1.0;
    bool hasDot = false;
    bool hasDigit = false;

    for(int i = 0; i < trimmed.Length(); i++){
        char ch = trimmed[i];
        if(ch == '.'){
            if(hasDot){
                throw invalid_argument("Invalid number");
            }
            hasDot = true;
        }
        else if(ch >= '0' && ch <= '9'){
            hasDigit = true;
            int digit = ch - '0';
            if(!hasDot){
                result = result * 10 + digit;
            }
            else{
                divisor *= 10;
                result += digit/divisor;
            }
        }
        else{
            throw invalid_argument("Invalid string");
        }
    }
    if(!hasDigit){
        throw invalid_argument("Invalid string");
    }
    return isNegative ? -result : result;
}

CMyString& CMyString :: operator =(const CMyString& other){
    if(this == &other){
        return *this;
    }

    if(m_pData != nullptr){
        delete[] m_pData;
        m_pData = nullptr;
        m_nLength = other.m_nLength;
    }

    if(other.m_pData != nullptr && other.m_nLength > 0){
        m_nLength = other.m_nLength;
        m_pData = new char[m_nLength + 1];
        for(int i = 0; i < m_nLength; i++){
            m_pData[i] = other.m_pData[i];
        }
    }
    return *this;
}

CMyString& CMyString :: operator +=(const CMyString& other){
   if(other.m_pData == nullptr || other.m_nLength == 0) return *this;
   int new_nLength = m_nLength + other.m_nLength;
   char* new_pData = new char[new_nLength + 1];
   if(m_pData != nullptr) CMyStrCpy(new_pData, m_pData);
   else new_pData[0] = '\0';
   CMyStrCat(new_pData, other.m_pData);
   delete[] m_pData;
   m_pData = new_pData;
   m_nLength = new_nLength;
   return *this;  
}

CMyString CMyString :: operator +(const CMyString& other) const{
    CMyString result(*this);
    result += other;
    return result;
}

char& CMyString :: operator [](const int& index) const{
    if(m_pData == nullptr || index < 0 || index >= m_nLength){
        throw out_of_range("CMyString::operator[]: Index out of range");
    }
    return m_pData[index];
}

bool CMyString :: operator ==(const CMyString& other) const{
    if(m_nLength != other.m_nLength) return false;
    if(m_pData == nullptr && other.m_pData == nullptr) return true;
    return CMyStrCmp(m_pData, other.m_pData) == 0;
}

bool CMyString :: operator !=(const CMyString& other) const{
    return !(*this == other);
}

bool CMyString :: operator <(const CMyString& other) const{
    if(m_pData == nullptr && other.m_pData == nullptr) return false;
    if(m_pData == nullptr) return true;
    if(other.m_pData == nullptr) return false;
    return CMyStrCmp(m_pData, other.m_pData) < 0;
}

bool  CMyString :: operator >(const CMyString& other) const{
    return other < *this;
}

istream& operator >>(istream& is, CMyString& str){
    char buffer[1000];
    if(is >> buffer){
        delete[] str.m_pData;
        str.m_nLength = CMyString::CMyStrLen(buffer);
        str.m_pData = new char[str.m_nLength + 1];
        CMyString::CMyStrCpy(str.m_pData, buffer);
        str.m_pData[str.m_nLength] = '\0';
    }
    return is;
}

ostream& operator << (ostream& os,const CMyString& str){
    if(str.m_pData != nullptr){
        os << str.m_pData;
    }
    return os;
}

int CMyString::Length() const{
    return m_nLength;
}

CMyString CMyString::SubString(int start, int count) const{
    if(m_pData == nullptr || start < 0 || start >= m_nLength || count <= 0){
        return CMyString("");
    }

    if(start + count >= m_nLength){
        count = m_nLength - start;
    }

    char* buffer = new char[count + 1];
    for(int i = 0; i < count; i++){
        buffer[i] = m_pData[start + i];
    }
    buffer[count] = '\0';
    
    CMyString result(buffer);
    delete[] buffer;
    return result;
}

CMyString CMyString::ToUpper() const{
    CMyString result(*this);
    if(result.m_pData != nullptr){
        for(int i = 0; i < result.m_nLength; i++){
            if(result.m_pData[i] >= 'a' && result.m_pData[i] <= 'z'){
                result.m_pData[i] -= 32;
            }
        }
    }
    return result;
}

CMyString CMyString::ToLower() const{
    CMyString result(*this);
    if(result.m_pData != nullptr){
        for(int i = 0; i < result.m_nLength; i++){
            if(result.m_pData[i] >= 'A' && result.m_pData[i] <= 'Z'){
                result.m_pData[i] += 32;
            }
        }
    }
    return result;
}

CMyString  CMyString::Trim() const{
    if(m_pData == nullptr || m_nLength ==0){
        return CMyString("");
    }

    int left = 0;
    while(left < m_nLength && (m_pData[left] == ' ' || m_pData[left] == '\t' || m_pData[left] == '\n' || m_pData[left] =='\r')){
        left++;
    }
    int right = m_nLength - 1;
    while(right >= left && (m_pData[right] == ' ' || m_pData[right] == '\t' || m_pData[right] == '\n' || m_pData[right] =='\r')){
        right--;
    }

    if(left > right){
        return CMyString("");
    }

    return SubString(left, right - left + 1);
}

int CMyString::Find(const CMyString& sub) const{
    if(m_pData == nullptr || sub.m_pData == nullptr || sub.m_nLength == 0 || sub.m_nLength > m_nLength){
        return -1;
    }
    for(int i = 0 ; i <=m_nLength-sub.m_nLength; i++){
        int j = 0;
        while( j < sub.m_nLength && m_pData[i + j] == sub.m_pData[j]){
            j++;
        }
        if(j == sub.m_nLength) return i;
    }
    return -1;
}

CMyArray<CMyString> CMyString::Split(char delimeter) const{
    CMyArray<CMyString> result;

    if(m_pData == nullptr || m_nLength == 0) return result;

    int start = 0;

    for(int i = 0; i <= m_nLength; i++){
        if(i == m_nLength || m_pData[i] == delimeter){
            int count = i - start;
            result.PushBack(SubString(start, count));
            start = i + 1;
        }
    }
    return result;
}