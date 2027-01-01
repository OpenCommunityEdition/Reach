/* ---------- headers */

#include "havok\hkbase\hkColorClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const ExtendedColorsItems[] =
{
    { hkColor::MAROON, "MAROON" },
    { hkColor::DARKRED, "DARKRED" },
    { hkColor::RED, "RED" },
    { hkColor::LIGHTPINK, "LIGHTPINK" },
    { hkColor::CRIMSON, "CRIMSON" },
    { hkColor::PALEVIOLETRED, "PALEVIOLETRED" },
    { hkColor::HOTPINK, "HOTPINK" },
    { hkColor::DEEPPINK, "DEEPPINK" },
    { hkColor::MEDIUMVIOLETRED, "MEDIUMVIOLETRED" },
    { hkColor::PURPLE, "PURPLE" },
    { hkColor::DARKMAGENTA, "DARKMAGENTA" },
    { hkColor::ORCHID, "ORCHID" },
    { hkColor::THISTLE, "THISTLE" },
    { hkColor::PLUM, "PLUM" },
    { hkColor::VIOLET, "VIOLET" },
    { hkColor::FUCHSIA, "FUCHSIA" },
    { hkColor::MAGENTA, "MAGENTA" },
    { hkColor::MEDIUMORCHID, "MEDIUMORCHID" },
    { hkColor::DARKVIOLET, "DARKVIOLET" },
    { hkColor::DARKORCHID, "DARKORCHID" },
    { hkColor::BLUEVIOLET, "BLUEVIOLET" },
    { hkColor::INDIGO, "INDIGO" },
    { hkColor::MEDIUMPURPLE, "MEDIUMPURPLE" },
    { hkColor::SLATEBLUE, "SLATEBLUE" },
    { hkColor::MEDIUMSLATEBLUE, "MEDIUMSLATEBLUE" },
    { hkColor::DARKBLUE, "DARKBLUE" },
    { hkColor::MEDIUMBLUE, "MEDIUMBLUE" },
    { hkColor::BLUE, "BLUE" },
    { hkColor::NAVY, "NAVY" },
    { hkColor::MIDNIGHTBLUE, "MIDNIGHTBLUE" },
    { hkColor::DARKSLATEBLUE, "DARKSLATEBLUE" },
    { hkColor::ROYALBLUE, "ROYALBLUE" },
    { hkColor::CORNFLOWERBLUE, "CORNFLOWERBLUE" },
    { hkColor::LIGHTSTEELBLUE, "LIGHTSTEELBLUE" },
    { hkColor::ALICEBLUE, "ALICEBLUE" },
    { hkColor::GHOSTWHITE, "GHOSTWHITE" },
    { hkColor::LAVENDER, "LAVENDER" },
    { hkColor::DODGERBLUE, "DODGERBLUE" },
    { hkColor::STEELBLUE, "STEELBLUE" },
    { hkColor::DEEPSKYBLUE, "DEEPSKYBLUE" },
    { hkColor::SLATEGRAY, "SLATEGRAY" },
    { hkColor::LIGHTSLATEGRAY, "LIGHTSLATEGRAY" },
    { hkColor::LIGHTSKYBLUE, "LIGHTSKYBLUE" },
    { hkColor::SKYBLUE, "SKYBLUE" },
    { hkColor::LIGHTBLUE, "LIGHTBLUE" },
    { hkColor::TEAL, "TEAL" },
    { hkColor::DARKCYAN, "DARKCYAN" },
    { hkColor::DARKTURQUOISE, "DARKTURQUOISE" },
    { hkColor::CYAN, "CYAN" },
    { hkColor::MEDIUMTURQUOISE, "MEDIUMTURQUOISE" },
    { hkColor::CADETBLUE, "CADETBLUE" },
    { hkColor::PALETURQUOISE, "PALETURQUOISE" },
    { hkColor::LIGHTCYAN, "LIGHTCYAN" },
    { hkColor::AZURE, "AZURE" },
    { hkColor::LIGHTSEAGREEN, "LIGHTSEAGREEN" },
    { hkColor::TURQUOISE, "TURQUOISE" },
    { hkColor::POWDERBLUE, "POWDERBLUE" },
    { hkColor::DARKSLATEGRAY, "DARKSLATEGRAY" },
    { hkColor::AQUAMARINE, "AQUAMARINE" },
    { hkColor::MEDIUMSPRINGGREEN, "MEDIUMSPRINGGREEN" },
    { hkColor::MEDIUMAQUAMARINE, "MEDIUMAQUAMARINE" },
    { hkColor::SPRINGGREEN, "SPRINGGREEN" },
    { hkColor::MEDIUMSEAGREEN, "MEDIUMSEAGREEN" },
    { hkColor::SEAGREEN, "SEAGREEN" },
    { hkColor::LIMEGREEN, "LIMEGREEN" },
    { hkColor::DARKGREEN, "DARKGREEN" },
    { hkColor::GREEN, "GREEN" },
    { hkColor::LIME, "LIME" },
    { hkColor::FORESTGREEN, "FORESTGREEN" },
    { hkColor::DARKSEAGREEN, "DARKSEAGREEN" },
    { hkColor::LIGHTGREEN, "LIGHTGREEN" },
    { hkColor::PALEGREEN, "PALEGREEN" },
    { hkColor::MINTCREAM, "MINTCREAM" },
    { hkColor::HONEYDEW, "HONEYDEW" },
    { hkColor::CHARTREUSE, "CHARTREUSE" },
    { hkColor::LAWNGREEN, "LAWNGREEN" },
    { hkColor::OLIVEDRAB, "OLIVEDRAB" },
    { hkColor::DARKOLIVEGREEN, "DARKOLIVEGREEN" },
    { hkColor::YELLOWGREEN, "YELLOWGREEN" },
    { hkColor::GREENYELLOW, "GREENYELLOW" },
    { hkColor::BEIGE, "BEIGE" },
    { hkColor::LINEN, "LINEN" },
    { hkColor::LIGHTGOLDENRODYELLOW, "LIGHTGOLDENRODYELLOW" },
    { hkColor::OLIVE, "OLIVE" },
    { hkColor::YELLOW, "YELLOW" },
    { hkColor::LIGHTYELLOW, "LIGHTYELLOW" },
    { hkColor::IVORY, "IVORY" },
    { hkColor::DARKKHAKI, "DARKKHAKI" },
    { hkColor::KHAKI, "KHAKI" },
    { hkColor::PALEGOLDENROD, "PALEGOLDENROD" },
    { hkColor::WHEAT, "WHEAT" },
    { hkColor::GOLD, "GOLD" },
    { hkColor::LEMONCHIFFON, "LEMONCHIFFON" },
    { hkColor::PAPAYAWHIP, "PAPAYAWHIP" },
    { hkColor::DARKGOLDENROD, "DARKGOLDENROD" },
    { hkColor::GOLDENROD, "GOLDENROD" },
    { hkColor::ANTIQUEWHITE, "ANTIQUEWHITE" },
    { hkColor::CORNSILK, "CORNSILK" },
    { hkColor::OLDLACE, "OLDLACE" },
    { hkColor::MOCCASIN, "MOCCASIN" },
    { hkColor::NAVAJOWHITE, "NAVAJOWHITE" },
    { hkColor::ORANGE, "ORANGE" },
    { hkColor::BISQUE, "BISQUE" },
    { hkColor::TAN, "TAN" },
    { hkColor::DARKORANGE, "DARKORANGE" },
    { hkColor::BURLYWOOD, "BURLYWOOD" },
    { hkColor::SADDLEBROWN, "SADDLEBROWN" },
    { hkColor::SANDYBROWN, "SANDYBROWN" },
    { hkColor::BLANCHEDALMOND, "BLANCHEDALMOND" },
    { hkColor::LAVENDERBLUSH, "LAVENDERBLUSH" },
    { hkColor::SEASHELL, "SEASHELL" },
    { hkColor::FLORALWHITE, "FLORALWHITE" },
    { hkColor::SNOW, "SNOW" },
    { hkColor::PERU, "PERU" },
    { hkColor::PEACHPUFF, "PEACHPUFF" },
    { hkColor::CHOCOLATE, "CHOCOLATE" },
    { hkColor::SIENNA, "SIENNA" },
    { hkColor::LIGHTSALMON, "LIGHTSALMON" },
    { hkColor::CORAL, "CORAL" },
    { hkColor::DARKSALMON, "DARKSALMON" },
    { hkColor::MISTYROSE, "MISTYROSE" },
    { hkColor::ORANGERED, "ORANGERED" },
    { hkColor::SALMON, "SALMON" },
    { hkColor::TOMATO, "TOMATO" },
    { hkColor::ROSYBROWN, "ROSYBROWN" },
    { hkColor::PINK, "PINK" },
    { hkColor::INDIANRED, "INDIANRED" },
    { hkColor::LIGHTCORAL, "LIGHTCORAL" },
    { hkColor::BROWN, "BROWN" },
    { hkColor::FIREBRICK, "FIREBRICK" },
    { hkColor::BLACK, "BLACK" },
    { hkColor::DIMGRAY, "DIMGRAY" },
    { hkColor::GRAY, "GRAY" },
    { hkColor::DARKGRAY, "DARKGRAY" },
    { hkColor::SILVER, "SILVER" },
    { hkColor::LIGHTGREY, "LIGHTGREY" },
    { hkColor::GAINSBORO, "GAINSBORO" },
    { hkColor::WHITESMOKE, "WHITESMOKE" },
    { hkColor::WHITE, "WHITE" },
    { hkColor::GREY, "GREY" },
    { hkColor::GREY25, "GREY25" },
    { hkColor::GREY50, "GREY50" },
    { hkColor::GREY75, "GREY75" }
};

static hkInternalClassEnum const hkColorEnums[] =
{
    { "ExtendedColors", ExtendedColorsItems, 143, 0, 0 }
};

hkClassEnum const * hkColorExtendedColorsEnum = reinterpret_cast<hkClassEnum const *>(&hkColorEnums[0]);

hkClass const hkColorClass(
    "hkColor", 0, sizeof(hkColor), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkColorEnums), 1, 0, 0,
    0, 0, 0, 0);

hkClass const & hkColor::staticClass()
{
    return hkColorClass;
}

void cleanupLoadedObjecthkColor(void * object)
{
    static_cast<hkColor *>(object)->~hkColor();
}

hkTypeInfo const hkColorTypeInfo("hkColor", 0, cleanupLoadedObjecthkColor, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkColorExtendedColorsEnum; // "?hkColorExtendedColorsEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkColorClass; // "?hkColorClass@@3VhkClass@@B"
// class hkTypeInfo const hkColorTypeInfo; // "?hkColorTypeInfo@@3VhkTypeInfo@@B"

// private: static class hkClass const & hkColor::staticClass(void);
// void cleanupLoadedObjecthkColor(void *);

//private: static class hkClass const & hkColor::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkColor@@CAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkColor(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkColor@@YAXPAX@Z");
//};

