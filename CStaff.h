#ifndef C_STAFF_H
#define C_STAFF_H
#include "CMyString.h"
#include "CPerson.h"

class CStaff : public CPerson{
private:
    CMyString m_Shift;
    CMyString m_Role;
public:
    CStaff();
    CStaff(const CMyString& staffId, const CMyString& fullName, const CMyString& phone, const CMyString& shift, const CMyString& role): CPerson(staffId, fullName, phone), m_Shift(shift), m_Role(role){}
    virtual ~CStaff() = default;

    CMyString GetStaffId() const;
    CMyString GetShift() const;
    CMyString GetRole() const;

    void SetShift(const CMyString& shift);
    void SetRole(const CMyString& role);

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};
#endif