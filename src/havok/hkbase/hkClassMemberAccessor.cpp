/* ---------- headers */

#include "havok\hkbase\hkClassMemberAccessor.h"

#include "havok\hkbase\hkError.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Reflection\\hkClassMemberAccessor.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkClassMemberAccessor::connect(void * obj, hkClassMember const * mem)
{
#line 16
    HK_ASSERT(0x2a93cc79, obj != HK_NULL);
    HK_ASSERT(0x40645d7c, mem != HK_NULL);
    m_address = static_cast<char *>(obj) + mem->getOffset();
    m_member = mem;
}

void hkClassMemberAccessor::connect(void * obj, hkClass const & klass, char const * memberName)
{
#line 25
    HK_ASSERT(0x2a93cc79, obj != HK_NULL);
    HK_ASSERT(0x6be6f5df, memberName != HK_NULL);
    m_address = HK_NULL;
    m_member = klass.getMemberByName(memberName);
    if (m_member)
    {
        m_address = static_cast<char *>(obj) + m_member->getOffset();
    }
    else
    {
#line 36
        HK_ASSERT(0x25dd405b, 0);
    }
}

hkClassMemberAccessor::hkClassMemberAccessor(void * obj, hkClassMember const * mem)
{
    connect(obj, mem);
}

hkClassMemberAccessor::hkClassMemberAccessor(hkVariant const & v, char const * memberName)
{
    connect(v.m_object, *v.m_class, memberName);
}

hkClassMemberAccessor::hkClassMemberAccessor(void * obj, hkClass const & klass, char const * memberName)
{
    connect(obj, klass, memberName);
}

hkBool hkClassMemberAccessor::isOk() const
{
    return m_address != HK_NULL;
}

void * hkClassMemberAccessor::asRaw() const
{
#line 62
    HK_ASSERT(0x4463949a, isOk());
    return m_address;
}

void * hkClassMemberAccessor::getAddress() const
{
#line 68
    HK_ASSERT(0x4463949a, isOk());
    return m_address;
}

void * & hkClassMemberAccessor::asPointer(int index) const
{
#line 74
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<void * *>(m_address)[index];
}

char * & hkClassMemberAccessor::asCstring(int index) const
{
#line 80
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<char * *>(m_address)[index];
}

hkStringPtr & hkClassMemberAccessor::asStringPtr(int index) const
{
#line 86
    HK_ASSERT(0x2ba4dfdc, isOk());
    return static_cast<hkStringPtr *>(m_address)[index];
}

hkBool & hkClassMemberAccessor::asBool(int index) const
{
#line 92
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<hkBool *>(m_address)[index];
}

float & hkClassMemberAccessor::asReal(int index) const
{
#line 98
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<float *>(m_address)[index];
}

hkHalf & hkClassMemberAccessor::asHalf(int index) const
{
#line 104
    HK_ASSERT(0x1c46d0c2, isOk());
    return static_cast<hkHalf *>(m_address)[index];
}

int & hkClassMemberAccessor::asInt32(int index) const
{
#line 110
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<int *>(m_address)[index];
}

unsigned int & hkClassMemberAccessor::asUint32(int index) const
{
#line 116
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<unsigned int *>(m_address)[index];
}

__int64 & hkClassMemberAccessor::asInt64(int index) const
{
#line 122
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<__int64 *>(m_address)[index];
}

unsigned __int64 & hkClassMemberAccessor::asUint64(int index) const
{
#line 128
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<unsigned __int64 *>(m_address)[index];
}

unsigned long & hkClassMemberAccessor::asUlong(int index) const
{
#line 134
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<unsigned long *>(m_address)[index];
}

short & hkClassMemberAccessor::asInt16(int index) const
{
#line 140
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<short *>(m_address)[index];
}

unsigned short & hkClassMemberAccessor::asUint16(int index) const
{
#line 146
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<unsigned short *>(m_address)[index];
}

signed char & hkClassMemberAccessor::asInt8(int index) const
{
#line 152
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<signed char *>(m_address)[index];
}

unsigned char & hkClassMemberAccessor::asUint8(int index) const
{
#line 158
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<unsigned char *>(m_address)[index];
}

hkClassMemberAccessor::Vector4 & hkClassMemberAccessor::asVector4(int index) const
{
#line 164
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<Vector4 *>(m_address)[index];
}

hkClassMemberAccessor::Matrix3 & hkClassMemberAccessor::asMatrix3(int index) const
{
#line 170
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<Matrix3 *>(m_address)[index];
}

hkClassMemberAccessor::Transform & hkClassMemberAccessor::asTransform(int index) const
{
#line 176
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<Transform *>(m_address)[index];
}

hkClassMemberAccessor::Matrix3 & hkClassMemberAccessor::asRotation(int index) const
{
#line 182
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<Matrix3 *>(m_address)[index];
}

hkClassMemberAccessor::SimpleArray & hkClassMemberAccessor::asSimpleArray(int index) const
{
#line 188
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<SimpleArray *>(m_address)[index];
}

hkClassMemberAccessor::HomogeneousArray & hkClassMemberAccessor::asHomogeneousArray(int index) const
{
#line 194
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<HomogeneousArray *>(m_address)[index];
}

hkVariant & hkClassMemberAccessor::asVariant(int index) const
{
#line 200
    HK_ASSERT(0x4463949a, isOk());
    return static_cast<hkVariant *>(m_address)[index];
}

hkClassMember const & hkClassMemberAccessor::getClassMember() const
{
#line 206
    HK_ASSERT(0x4463949a, isOk());
    return *m_member;
}

hkClassMemberAccessor hkClassMemberAccessor::member(char const * name) const
{
#line 212
    HK_ASSERT(0x4463949a, isOk());
    HK_ASSERT(0x4463949b, name != HK_NULL);
    HK_ASSERT(0x4463949c, m_member->hasClass());
    HK_ASSERT(0x4463949d, m_member->getStructClass().getMemberByName(name) != HK_NULL);
    return hkClassMemberAccessor(m_address, m_member->getStructClass(), name);
}

hkClassAccessor hkClassMemberAccessor::object() const
{
    return hkClassAccessor(m_address, &m_member->getStructClass());
}

hkClassAccessor::hkClassAccessor(void * object, hkClass const * klass)
{
#line 228
    HK_ASSERT(0x6a8cbbd4, object != HK_NULL);
    HK_ASSERT(0x72cdb4e0, klass != HK_NULL);
    m_variant.m_object = object;
    m_variant.m_class = klass;
}

hkClassAccessor::hkClassAccessor(hkVariant & v)
    : m_variant(v)
{
#line 237
    HK_ASSERT(0x6a8cbbd4, v.m_object != HK_NULL);
    HK_ASSERT(0x72cdb4e0, v.m_class != HK_NULL);
}


/* ---------- private code */

/* ---------- reverse engineering */

// private: void hkClassMemberAccessor::connect(void *, class hkClassMember const *);
// private: void hkClassMemberAccessor::connect(void *, class hkClass const &, char const *);
// public: hkClassMemberAccessor::hkClassMemberAccessor(void *, class hkClassMember const *);
// public: hkClassMemberAccessor::hkClassMemberAccessor(struct hkVariant const &, char const *);
// public: hkClassMemberAccessor::hkClassMemberAccessor(void *, class hkClass const &, char const *);
// public: class hkBool hkClassMemberAccessor::isOk(void) const;
// public: void * hkClassMemberAccessor::asRaw(void) const;
// public: void * hkClassMemberAccessor::getAddress(void) const;
// public: void *& hkClassMemberAccessor::asPointer(int) const;
// public: char *& hkClassMemberAccessor::asCstring(int) const;
// public: class hkStringPtr & hkClassMemberAccessor::asStringPtr(int) const;
// public: class hkBool & hkClassMemberAccessor::asBool(int) const;
// public: float & hkClassMemberAccessor::asReal(int) const;
// public: class hkHalf & hkClassMemberAccessor::asHalf(int) const;
// public: int & hkClassMemberAccessor::asInt32(int) const;
// public: unsigned int & hkClassMemberAccessor::asUint32(int) const;
// public: __int64& hkClassMemberAccessor::asInt64(int) const;
// public: unsigned __int64& hkClassMemberAccessor::asUint64(int) const;
// public: unsigned long & hkClassMemberAccessor::asUlong(int) const;
// public: short & hkClassMemberAccessor::asInt16(int) const;
// public: unsigned short & hkClassMemberAccessor::asUint16(int) const;
// public: signed char & hkClassMemberAccessor::asInt8(int) const;
// public: unsigned char & hkClassMemberAccessor::asUint8(int) const;
// public: struct hkClassMemberAccessor::Vector4& hkClassMemberAccessor::asVector4(int) const;
// public: struct hkClassMemberAccessor::Matrix3& hkClassMemberAccessor::asMatrix3(int) const;
// public: struct hkClassMemberAccessor::Transform & hkClassMemberAccessor::asTransform(int) const;
// public: struct hkClassMemberAccessor::Matrix3& hkClassMemberAccessor::asRotation(int) const;
// public: struct hkClassMemberAccessor::SimpleArray & hkClassMemberAccessor::asSimpleArray(int) const;
// public: struct hkClassMemberAccessor::HomogeneousArray & hkClassMemberAccessor::asHomogeneousArray(int) const;
// public: struct hkVariant & hkClassMemberAccessor::asVariant(int) const;
// public: class hkClassMember const & hkClassMemberAccessor::getClassMember(void) const;
// public: class hkClassMemberAccessor hkClassMemberAccessor::member(char const *) const;
// public: class hkClassAccessor hkClassMemberAccessor::object(void) const;
// public: hkClassAccessor::hkClassAccessor(void *, class hkClass const *);
// public: hkClassAccessor::hkClassAccessor(struct hkVariant &);
// public: class hkBool hkClassMember::hasClass(void) const;

//private: void hkClassMemberAccessor::connect(void *, class hkClassMember const *)
//{
//    mangled_ppc("?connect@hkClassMemberAccessor@@AAAXPAXPBVhkClassMember@@@Z");
//};

//private: void hkClassMemberAccessor::connect(void *, class hkClass const &, char const *)
//{
//    mangled_ppc("?connect@hkClassMemberAccessor@@AAAXPAXABVhkClass@@PBD@Z");
//};

//public: hkClassMemberAccessor::hkClassMemberAccessor(void *, class hkClassMember const *)
//{
//    mangled_ppc("??0hkClassMemberAccessor@@QAA@PAXPBVhkClassMember@@@Z");
//};

//public: hkClassMemberAccessor::hkClassMemberAccessor(struct hkVariant const &, char const *)
//{
//    mangled_ppc("??0hkClassMemberAccessor@@QAA@ABUhkVariant@@PBD@Z");
//};

//public: hkClassMemberAccessor::hkClassMemberAccessor(void *, class hkClass const &, char const *)
//{
//    mangled_ppc("??0hkClassMemberAccessor@@QAA@PAXABVhkClass@@PBD@Z");
//};

//public: class hkBool hkClassMemberAccessor::isOk(void) const
//{
//    mangled_ppc("?isOk@hkClassMemberAccessor@@QBA?AVhkBool@@XZ");
//};

//public: void * hkClassMemberAccessor::asRaw(void) const
//{
//    mangled_ppc("?asRaw@hkClassMemberAccessor@@QBAPAXXZ");
//};

//public: void * hkClassMemberAccessor::getAddress(void) const
//{
//    mangled_ppc("?getAddress@hkClassMemberAccessor@@QBAPAXXZ");
//};

//public: void *& hkClassMemberAccessor::asPointer(int) const
//{
//    mangled_ppc("?asPointer@hkClassMemberAccessor@@QBAAAPAXH@Z");
//};

//public: char *& hkClassMemberAccessor::asCstring(int) const
//{
//    mangled_ppc("?asCstring@hkClassMemberAccessor@@QBAAAPADH@Z");
//};

//public: class hkStringPtr & hkClassMemberAccessor::asStringPtr(int) const
//{
//    mangled_ppc("?asStringPtr@hkClassMemberAccessor@@QBAAAVhkStringPtr@@H@Z");
//};

//public: class hkBool & hkClassMemberAccessor::asBool(int) const
//{
//    mangled_ppc("?asBool@hkClassMemberAccessor@@QBAAAVhkBool@@H@Z");
//};

//public: float & hkClassMemberAccessor::asReal(int) const
//{
//    mangled_ppc("?asReal@hkClassMemberAccessor@@QBAAAMH@Z");
//};

//public: class hkHalf & hkClassMemberAccessor::asHalf(int) const
//{
//    mangled_ppc("?asHalf@hkClassMemberAccessor@@QBAAAVhkHalf@@H@Z");
//};

//public: int & hkClassMemberAccessor::asInt32(int) const
//{
//    mangled_ppc("?asInt32@hkClassMemberAccessor@@QBAAAHH@Z");
//};

//public: unsigned int & hkClassMemberAccessor::asUint32(int) const
//{
//    mangled_ppc("?asUint32@hkClassMemberAccessor@@QBAAAIH@Z");
//};

//public: __int64& hkClassMemberAccessor::asInt64(int) const
//{
//    mangled_ppc("?asInt64@hkClassMemberAccessor@@QBAAA_JH@Z");
//};

//public: unsigned __int64& hkClassMemberAccessor::asUint64(int) const
//{
//    mangled_ppc("?asUint64@hkClassMemberAccessor@@QBAAA_KH@Z");
//};

//public: unsigned long & hkClassMemberAccessor::asUlong(int) const
//{
//    mangled_ppc("?asUlong@hkClassMemberAccessor@@QBAAAKH@Z");
//};

//public: short & hkClassMemberAccessor::asInt16(int) const
//{
//    mangled_ppc("?asInt16@hkClassMemberAccessor@@QBAAAFH@Z");
//};

//public: unsigned short & hkClassMemberAccessor::asUint16(int) const
//{
//    mangled_ppc("?asUint16@hkClassMemberAccessor@@QBAAAGH@Z");
//};

//public: signed char & hkClassMemberAccessor::asInt8(int) const
//{
//    mangled_ppc("?asInt8@hkClassMemberAccessor@@QBAAACH@Z");
//};

//public: unsigned char & hkClassMemberAccessor::asUint8(int) const
//{
//    mangled_ppc("?asUint8@hkClassMemberAccessor@@QBAAAEH@Z");
//};

//public: struct hkClassMemberAccessor::Vector4& hkClassMemberAccessor::asVector4(int) const
//{
//    mangled_ppc("?asVector4@hkClassMemberAccessor@@QBAAAUVector4@1@H@Z");
//};

//public: struct hkClassMemberAccessor::Matrix3& hkClassMemberAccessor::asMatrix3(int) const
//{
//    mangled_ppc("?asMatrix3@hkClassMemberAccessor@@QBAAAUMatrix3@1@H@Z");
//};

//public: struct hkClassMemberAccessor::Transform & hkClassMemberAccessor::asTransform(int) const
//{
//    mangled_ppc("?asTransform@hkClassMemberAccessor@@QBAAAUTransform@1@H@Z");
//};

//public: struct hkClassMemberAccessor::Matrix3& hkClassMemberAccessor::asRotation(int) const
//{
//    mangled_ppc("?asRotation@hkClassMemberAccessor@@QBAAAUMatrix3@1@H@Z");
//};

//public: struct hkClassMemberAccessor::SimpleArray & hkClassMemberAccessor::asSimpleArray(int) const
//{
//    mangled_ppc("?asSimpleArray@hkClassMemberAccessor@@QBAAAUSimpleArray@1@H@Z");
//};

//public: struct hkClassMemberAccessor::HomogeneousArray & hkClassMemberAccessor::asHomogeneousArray(int) const
//{
//    mangled_ppc("?asHomogeneousArray@hkClassMemberAccessor@@QBAAAUHomogeneousArray@1@H@Z");
//};

//public: struct hkVariant & hkClassMemberAccessor::asVariant(int) const
//{
//    mangled_ppc("?asVariant@hkClassMemberAccessor@@QBAAAUhkVariant@@H@Z");
//};

//public: class hkClassMember const & hkClassMemberAccessor::getClassMember(void) const
//{
//    mangled_ppc("?getClassMember@hkClassMemberAccessor@@QBAABVhkClassMember@@XZ");
//};

//public: class hkClassMemberAccessor hkClassMemberAccessor::member(char const *) const
//{
//    mangled_ppc("?member@hkClassMemberAccessor@@QBA?AV1@PBD@Z");
//};

//public: class hkClassAccessor hkClassMemberAccessor::object(void) const
//{
//    mangled_ppc("?object@hkClassMemberAccessor@@QBA?AVhkClassAccessor@@XZ");
//};

//public: hkClassAccessor::hkClassAccessor(void *, class hkClass const *)
//{
//    mangled_ppc("??0hkClassAccessor@@QAA@PAXPBVhkClass@@@Z");
//};

//public: hkClassAccessor::hkClassAccessor(struct hkVariant &)
//{
//    mangled_ppc("??0hkClassAccessor@@QAA@AAUhkVariant@@@Z");
//};

//public: class hkBool hkClassMember::hasClass(void) const
//{
//    mangled_ppc("?hasClass@hkClassMember@@QBA?AVhkBool@@XZ");
//};

