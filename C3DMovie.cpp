#include "C3DMovie.h"

CMyString C3DMovie :: GetSubTitleType() const{return m_SubTitleType;}

double C3DMovie ::  Get3DGlassFee() const{return m_3DGlassFee;}

CMyString C3DMovie :: Get3DAudioFormat() const{return m_3DAudioFormat;}

void C3DMovie :: SetSubTitleType(const CMyString& SubTitleType){
    CMyString trimmed = SubTitleType.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("C3DMovie::SetSubTitleType: Invalid subtitle");
    }
    m_SubTitleType = trimmed;
}

void C3DMovie :: Set3DGlassesFee(const double& GlassFee){
    if(GlassFee < 0.0){
        throw invalid_argument("C3DmOVIE::Set3DGlassesFee: Glass 3D Sub Fee must be not negative");
    }
    m_3DGlassFee = GlassFee;
}

void C3DMovie :: Set3DAudioFormat(const CMyString& AudioFormat){
    CMyString trimmed = AudioFormat.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("C3DMovie::Set3DAudioFormat: Invalid format music");
    }
    m_3DAudioFormat = trimmed;
}

CMyString C3DMovie :: GetFormatType() const{
    return CMyString("3D");
}

double C3DMovie :: GetEffectiveBasePrice() const{
    return m_3DGlassFee + m_BasePrice;
}

CMovie*  C3DMovie :: Clone() const{
    return new C3DMovie(*this);
}

void C3DMovie :: PrintInfo() const{
    cout << "[3D MOVIE]";
    CMovie::PrintInfo();
    cout << " | Sub Fee 3D Glass: " << m_3DAudioFormat << " VND"
    << " | Audio: " << m_3DAudioFormat << endl;
}

CMyString C3DMovie :: ToFileString() const{
    CMyString sep(",");
    return CMyString("3D") + sep + CMovie::ToFileString() + sep + CMyString::DoubleToMyString(m_3DGlassFee) + sep + m_3DAudioFormat;
}

void C3DMovie :: FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() < 9 || parts[0].Trim().ToUpper() != CMyString("3D")){
        throw invalid_argument("C3DMovie::FromFileString:: 3D CSV Fomrat is invalid");
    }
    CMovie::FromFileString(line);
    Set3DGlassesFee(CMyString::MyStringtoDouble(parts[7]));
    Set3DAudioFormat(parts[8]);
}