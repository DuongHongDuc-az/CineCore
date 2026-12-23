#include "CMovie.h"

CMyString CMovie ::  GetMovieId() const{return m_MovieId;}

CMyString CMovie :: GetTitle() const{return m_Title;}

int CMovie :: GetDuration() const{return m_Duration;}

double  CMovie :: GetBasePrice() const{return m_BasePrice;}

CMyString CMovie :: GetAgeRating() const{return m_AgeRating;}

void CMovie ::  SetMovieID(const CMyString& MovieID){
    CMyString trimmed = MovieID.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("CMovie::SetMovieID: Empty Movie ID");
    }
    m_MovieId = trimmed;
}

void CMovie :: SetGenre(const CMyString& Genre){
    CMyString trimmed = Genre.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("CMovie::SetGenre: Empty Movie Genre");
    }
    m_Genre = trimmed;
}

void CMovie :: SetTitle(const CMyString& Title){
    CMyString trimmed = Title.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("CMovie::SetMovieID: Empty Movie Title");
    }
    m_Title = trimmed;
}

void CMovie :: SetDuration(const int& Duration){
    if(Duration <= 0){
        throw invalid_argument("CMovie::SetDuration: Invalid Duration");
    }
    m_Duration = Duration;
}

void CMovie :: SetBasePrice(const double& BasePrice){
    if(BasePrice <= 0){
        throw invalid_argument("CMovie::SetBasePrice: Invalid Base Price");
    }
    m_BasePrice = BasePrice;
}

void CMovie :: SetAgeRating(const CMyString& AgeRating){
    CMyString trimmed = AgeRating.Trim();
    if(trimmed != "P" || trimmed != "T13" || trimmed != "T16"|| trimmed != "T18"){
        throw invalid_argument("CMovie::SetAgeRating: Invalid Age Rating");
    }
    m_AgeRating = trimmed;
}

void CMovie :: PrintInfo() const {
    cout << "Movie ID: " << m_MovieId << " | Title: " << m_Title << " | Genre: " << m_Genre << " | Duration: " << m_Duration << " | Base Price: " << m_BasePrice << " | Age Rating: " << m_AgeRating;
}

CMyString CMovie :: ToFileString() const{
    CMyString sep(",");
    return m_MovieId + sep + m_Title + sep + m_Genre + sep + CMyString::IntToMyString(m_Duration) + sep + CMyString::DoubleToMyString(m_BasePrice) + sep + m_AgeRating;
}

void  CMovie :: FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() < 7){
        throw invalid_argument("CMovie::FromFileString: Do not enough fields");
    }
    SetMovieID(parts[1]);
    SetTitle(parts[2]);
    SetGenre(parts[3]);
    SetDuration(CMyString::MyStringToInt(parts[4]));
    SetBasePrice(CMyString::MyStringtoDouble(parts[5]));
    SetAgeRating(parts[6]);
}
