#ifndef C_2D_MOVIE_H
#define C_2D_MOVIE_H
#include "CMovie.h"
class C2DMovie: public CMovie{
private:
    CMyString m_SubTitleType;
public:
    C2DMovie();
    C2DMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration, double base_price, const CMyString& age_rating, const CMyString& sub_title_type):
    CMovie(id, title, genre, duration, base_price, age_rating), m_SubTitleType(sub_title_type) {}
    virtual ~C2DMovie() = default;

    CMyString GetSubTitleType() const;
    
    void SetSubTitleType(const CMyString& SubTitle);

    virtual CMyString GetFormatType() const override;
    virtual double GetEffectiveBasePrice() const override;
    virtual CMovie* Clone() const override;

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};
#endif