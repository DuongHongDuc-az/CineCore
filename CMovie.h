#ifndef C_MOVIE_H
#define C_MOVIE_H
#include "CMyString.h"
#include "CMyArray.h"
#include "CMyMatrix.h"
#include "Interfaces.h"
class CMovie : public IPrintable, public ISerializable{
protected:
    CMyString m_MovieId;
    CMyString m_Title;
    CMyString m_Genre;
    int m_Duration;
    double m_BasePrice;
    CMyString m_AgeRating;
public:
    CMovie();
    CMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration, double base_price, const CMyString& age_rating):
    m_MovieId(id), m_Title(title), m_Genre(genre), m_Duration(duration), m_BasePrice(base_price), m_AgeRating(age_rating){}
    virtual ~CMovie() = default;

    CMyString GetMovieId() const;
    CMyString GetTitle() const;
    int GetDuration() const;
    double GetBasePrice() const;
    CMyString GetAgeRating() const;

    void SetMovieID(const CMyString& MovieID);
    void SetTitle(const CMyString& Title);
    void SetGenre(const CMyString& Genre);
    void SetDuration(const int& Duration);
    void SetBasePrice(const double& BasePrice);
    void SetAgeRating(const CMyString& AgeRating);

    virtual CMyString GetFormatType() const = 0;
    virtual double GetEffectiveBasePrice() const = 0;
    virtual CMovie* Clone() const = 0;

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};
#endif