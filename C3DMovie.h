#ifndef C_3D_MOVIE_H
#define C_3D_MOVIE_H
#include "CMovie.h"

class C3DMovie: public CMovie{
private:
    CMyString m_SubTitleType;
    double m_3DGlassFee;
    CMyString m_3DAudioFormat;
public:
    C3DMovie();
    C3DMovie(const CMyString& id, const CMyString& title, const CMyString& genre, int duration, double base_price, const CMyString& age_rating, const CMyString& sub_title_type, const double& GlassFee, const CMyString& audioFormat):
    CMovie(id, title, genre, duration, base_price, age_rating), m_SubTitleType(sub_title_type), m_3DGlassFee(GlassFee), m_3DAudioFormat(audioFormat){}
    virtual ~C3DMovie() = default;

    CMyString GetSubTitleType() const;
    double Get3DGlassFee() const;
    CMyString Get3DAudioFormat() const;

    void SetSubTitleType(const CMyString& SubTitleType);
    void Set3DGlassesFee(const double& GlassFee);
    void Set3DAudioFormat(const CMyString& AudioFormat);

    virtual CMyString GetFormatType() const override;
    virtual double GetEffectiveBasePrice() const override;
    virtual CMovie* Clone() const override;

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};
#endif