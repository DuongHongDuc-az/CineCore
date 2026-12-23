#include "C2DMovie.h"

CMyString C2DMovie :: GetSubTitleType() const{
    return m_SubTitleType;
}

void C2DMovie :: SetSubTitleType(const CMyString& SubTitleType){
    CMyString trimmed = SubTitleType.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("C2DMovie::SetSUbTitleType: Invalid Subtitle");
    }
    m_SubTitleType = trimmed;
}

CMyString C2DMovie :: GetFormatType() const{
    return CMyString("2D");
}

double C2DMovie :: GetEffectiveBasePrice() const{
    return m_BasePrice;
}

CMovie* C2DMovie :: Clone() const{
    return new C2DMovie(*this);
}

void C2DMovie :: PrintInfo() const{
    cout << "[2D Movie]";
    CMovie::PrintInfo();
    cout << " | Language:" << m_SubTitleType << endl;
}

CMyString C2DMovie :: ToFileString() const{
    CMyString sep(",");
    return CMyString("2D") + sep + CMovie::ToFileString() + sep + m_SubTitleType;
}

void C2DMovie :: FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() < 8 || parts[0].Trim().ToUpper() != CMyString("2D")){
        throw invalid_argument("C2DMovie::FromFileString: 2D Format is invalid");
    }

    CMovie::FromFileString(line);
    SetSubTitleType(parts[7]);
} 