/////////////////////////////////////////////////////////////////////////////
// Name:        encodings.cpp
// Purpose:     Enumerates strings and constants for language and encoding purposes
// Author:      Julian Smart
// Modified by:
// Created:     2006-01-09
// RCS-ID:      $Id: encodings.cpp,v 1.4 2007/01/16 01:49:58 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/module.h"
#include "wx/tokenzr.h"
#include "wx/fontmap.h"

#include "language/encodings.h"

class wxEncodingEnumeratorModule : public wxModule
{
    DECLARE_DYNAMIC_CLASS(wxEncodingEnumeratorModule )

    public:
        virtual bool OnInit()
        {
            wxEncodingEnumerator::Init();
            return true;
        }
        virtual void OnExit()
        {
            wxEncodingEnumerator::CleanUp();
        }
};

IMPLEMENT_DYNAMIC_CLASS(wxEncodingEnumeratorModule, wxModule)

// #define ADD_ENCODING(a, b) sm_encodingDisplayNames.Add(a); sm_encodingCanonicalNames.Add(b);
#define ADD_MS_ENCODING(a, b, c) sm_WindowsCharsetNames.Add(a); sm_WindowsCharsetCodes.Add(b); sm_WindowsCharsetEquivalentEncoding.Add(c);
#define ADD_LANGUAGE(code, name, descr) sm_WindowsLanguageNames.Add(descr); sm_WindowsLanguageISOCodes.Add(name); sm_WindowsLanguageCodes.Add(code);

wxArrayString wxEncodingEnumerator::sm_WindowsCharsetNames;
wxArrayString wxEncodingEnumerator::sm_WindowsLanguageNames;
wxArrayString wxEncodingEnumerator::sm_WindowsLanguageISOCodes;
wxArrayInt wxEncodingEnumerator::sm_WindowsCharsetCodes;
wxArrayInt wxEncodingEnumerator::sm_WindowsLanguageCodes;
wxArrayString wxEncodingEnumerator::sm_WindowsCharsetEquivalentEncoding;

/// Initialise if necessary
void wxEncodingEnumerator::Init()
{
    if (sm_WindowsCharsetNames.GetCount() > 0)
        return;

    // Name, charset code, and equivalent encoding to use when writing MS HTML Help files

    // See also http://www-kiv.zcu.cz/~luki/cs/cs-encodings-faq.html

    ADD_MS_ENCODING(_T("UTF-8"),            0,      _T("utf-8"))
    ADD_MS_ENCODING(_T("Default"),          1,      _T("iso-8859-1"))
    ADD_MS_ENCODING(_T("Symbol"),           2,      _T("iso-8859-1"))
    ADD_MS_ENCODING(_T("OEM"),              255,    _T("iso-8859-1"))
    ADD_MS_ENCODING(_T("ANSI"),             0,      _T("iso-8859-1"))
    ADD_MS_ENCODING(_T("Russian"),          204,    _T("windows-1251")) // ?
    // ADD_MS_ENCODING(_T("Latin 2 (EE)"),     238,    _T("windows-852")) // NOT equivalent to _T("iso-8859-2"), and not supported by wxWidgets!!
    ADD_MS_ENCODING(_T("Latin 2 (EE)"),     238,    _T("cp1250"))
    ADD_MS_ENCODING(_T("Greek"),            161,    _T("windows-1253"))
    ADD_MS_ENCODING(_T("Turkish"),          162,    _T("windows-1254"))
    ADD_MS_ENCODING(_T("Baltic"),           186,    _T("windows-1257"))
    ADD_MS_ENCODING(_T("Hebrew"),           177,    _T("windows-1255"))
    ADD_MS_ENCODING(_T("Arabic"),           178,    _T("windows-1256"))
    ADD_MS_ENCODING(_T("ShiftJIS"),         128,    _T("SJIS"))
    ADD_MS_ENCODING(_T("Hangeul"),          129,    _T("windows-1258")) // ?
    ADD_MS_ENCODING(_T("GB2313"),           134,    _T("GB2312"))
    ADD_MS_ENCODING(_T("Chinese Big 5"),    136,    _T("BIG5"))

    ADD_LANGUAGE(0x0800, 	_T(""),		_T("System Default Language"))
    ADD_LANGUAGE(0x0436, 	_T("af-ZA"), 	_T("Afrikaans (South Africa)"))
    ADD_LANGUAGE(0x041c, 	_T("sq-AL"), 	_T("Albanian (Albania)"))
    ADD_LANGUAGE(0x0484, 	_T("gsw-FR"), 	_T("Alsatian (France)"))
    ADD_LANGUAGE(0x045e, 	_T("am-ET"), 	_T("Amharic (Ethiopia)"))
    ADD_LANGUAGE(0x0401, 	_T("ar-SA"), 	_T("Arabic (Saudi Arabia)"))
    ADD_LANGUAGE(0x0801, 	_T("ar-IQ"), 	_T("Arabic (Iraq)"))
    ADD_LANGUAGE(0x0c01, 	_T("ar-EG"), 	_T("Arabic (Egypt)"))
    ADD_LANGUAGE(0x1001, 	_T("ar-LY"), 	_T("Arabic (Libya)"))
    ADD_LANGUAGE(0x1401, 	_T("ar-DZ"), 	_T("Arabic (Algeria)"))
    ADD_LANGUAGE(0x1801, 	_T("ar-MA"), 	_T("Arabic (Morocco)"))
    ADD_LANGUAGE(0x1c01, 	_T("ar-TN"), 	_T("Arabic (Tunisia)"))
    ADD_LANGUAGE(0x2001, 	_T("ar-OM"), 	_T("Arabic (Oman)"))
    ADD_LANGUAGE(0x2401, 	_T("ar-YE"), 	_T("Arabic (Yemen)"))
    ADD_LANGUAGE(0x2801, 	_T("ar-SY"), 	_T("Arabic (Syria)"))
    ADD_LANGUAGE(0x2c01, 	_T("ar-JO"), 	_T("Arabic (Jordan)"))
    ADD_LANGUAGE(0x3001, 	_T("ar-LB"), 	_T("Arabic (Lebanon)"))
    ADD_LANGUAGE(0x3401, 	_T("ar-KW"), 	_T("Arabic (Kuwait)"))
    ADD_LANGUAGE(0x3801, 	_T("ar-AE"), 	_T("Arabic (U.A.E.)"))
    ADD_LANGUAGE(0x3c01, 	_T("ar-BH"), 	_T("Arabic (Bahrain)"))
    ADD_LANGUAGE(0x4001, 	_T("ar-QA"), 	_T("Arabic (Qatar)"))
    ADD_LANGUAGE(0x042b, 	_T("hy-AM"), 	_T("Armenian (Armenia)"))
    ADD_LANGUAGE(0x044d, 	_T("as-IN"), 	_T("Assamese (India)"))
    ADD_LANGUAGE(0x042c, 	_T("az-AZ-Latn"), 	_T("Azeri (Latin)"))
    ADD_LANGUAGE(0x082c, 	_T("az-AZ-Cyrl"), 	_T("Azeri (Cyrillic)"))
    ADD_LANGUAGE(0x046d, 	_T("ba-RU"), 	_T("Bashkir(Russia)"))
    ADD_LANGUAGE(0x042d, 	_T("eu-ES"), 	_T("Basque"))
    ADD_LANGUAGE(0x0423, 	_T("be-BY"), 	_T("Belarusian (Belarus)"))
    ADD_LANGUAGE(0x0445, 	_T("bn-IN"), 	_T("Bengali (India)"))
    ADD_LANGUAGE(0x201a, 	_T("bs-BA-Cyrl"), 	_T("Bosnian (Bosnia and Herzegovina, Cyrillic)"))
    ADD_LANGUAGE(0x141a, 	_T("bs-BA-Latn"), 	_T("Bosnian (Bosnia and Herzegovina, Latin)"))
    ADD_LANGUAGE(0x047e, 	_T("br-FR"), 	_T("Breton (France)"))
    ADD_LANGUAGE(0x0402, 	_T("bg-BG"), 	_T("Bulgarian (Bulgaria)"))
    ADD_LANGUAGE(0x0403, 	_T("ca-ES"), 	_T("Catalan"))
    ADD_LANGUAGE(0x0004, 	_T("zh-CHS"), 	_T("Chinese (Simplified)"))
    ADD_LANGUAGE(0x0404, 	_T("zh-TW"), 	_T("Chinese (Taiwan)"))
    ADD_LANGUAGE(0x0804, 	_T("zh-CN"), 	_T("Chinese (PRC)"))
    ADD_LANGUAGE(0x0c04, 	_T("zh-HK"), 	_T("Chinese (Hong Kong SAR, PRC)"))
    ADD_LANGUAGE(0x1004, 	_T("zh-SG"), 	_T("Chinese (Singapore)"))
    ADD_LANGUAGE(0x1404, 	_T("zh-MO"), 	_T("Chinese (Macao SAR)"))
    ADD_LANGUAGE(0x7c04, 	_T("zh-CHT"), 	_T("Chinese (Traditional)"))
    ADD_LANGUAGE(0x0483, 	_T("co-FR"), 	_T("Corsican (France)."))
    ADD_LANGUAGE(0x041a, 	_T("hr-HR"), 	_T("Croatian (Croatia)"))
    ADD_LANGUAGE(0x101a, 	_T("hr-BA"), 	_T("Croatian (Bosnia and Herzegovina, Latin)"))
    ADD_LANGUAGE(0x0405, 	_T("cs-CZ"), 	_T("Czech (Czech Republic)"))
    ADD_LANGUAGE(0x0406, 	_T("da-DK"), 	_T("Danish (Denmark)"))
    ADD_LANGUAGE(0x048c, 	_T("gbz-AF"), 	_T("Dari (Afghanistan)"))
    ADD_LANGUAGE(0x0465, 	_T("div-MV"), 	_T("Divehi (Maldives)"))
    ADD_LANGUAGE(0x0413, 	_T("nl-NL"), 	_T("Dutch (Netherlands)"))
    ADD_LANGUAGE(0x0813, 	_T("nl-BE"), 	_T("Dutch (Belgium)"))
    ADD_LANGUAGE(0x0409, 	_T("en-US"), 	_T("English (United States)"))
    ADD_LANGUAGE(0x0809, 	_T("en-GB"), 	_T("English (United Kingdom)"))
    ADD_LANGUAGE(0x0c09, 	_T("en-AU"), 	_T("English (Australia)"))
    ADD_LANGUAGE(0x1009, 	_T("en-CA"), 	_T("English (Canada)"))
    ADD_LANGUAGE(0x1409, 	_T("en-NZ"), 	_T("English (New Zealand)"))
    ADD_LANGUAGE(0x1809, 	_T("en-IE"), 	_T("English (Ireland)"))
    ADD_LANGUAGE(0x1c09, 	_T("en-ZA"), 	_T("English (South Africa)"))
    ADD_LANGUAGE(0x2009, 	_T("en-JA"), 	_T("English (Jamaica)"))
    ADD_LANGUAGE(0x2409, 	_T("en-CB"), 	_T("English (Caribbean)"))
    ADD_LANGUAGE(0x2809, 	_T("en-BZ"), 	_T("English (Belize)"))
    ADD_LANGUAGE(0x2c09, 	_T("en-TT"), 	_T("English (Trinidad)"))
    ADD_LANGUAGE(0x3009, 	_T("en-ZW"), 	_T("English (Zimbabwe)"))
    ADD_LANGUAGE(0x3409, 	_T("en-PH"), 	_T("English (Philippines)"))
    ADD_LANGUAGE(0x4009, 	_T("en-IN"), 	_T("English (India)"))
    ADD_LANGUAGE(0x4409, 	_T("en-MY"), 	_T("English (Malaysia)"))
    ADD_LANGUAGE(0x4809, 	_T("en-SG"), 	_T("English (Singapore)"))
    ADD_LANGUAGE(0x0425, 	_T("et-EE"), 	_T("Estonian (Estonia)"))
    ADD_LANGUAGE(0x0438, 	_T("fo-FO"), 	_T("Faeroese (Faero Islands)"))
    ADD_LANGUAGE(0x464, 	_T("fil-PH"), 	_T("Filipino (Philippines)"))
    ADD_LANGUAGE(0x040b, 	_T("fi-FI"), 	_T("Finnish"))
    ADD_LANGUAGE(0x040c, 	_T("fr-FR"), 	_T("French (France)"))
    ADD_LANGUAGE(0x080c, 	_T("fr-BE"), 	_T("French (Belgium)"))
    ADD_LANGUAGE(0x0c0c, 	_T("fr-CA"), 	_T("French (Canada)"))
    ADD_LANGUAGE(0x100c, 	_T("fr-CH"), 	_T("French (Switzerland)"))
    ADD_LANGUAGE(0x140c, 	_T("fr-LU"), 	_T("French (Luxembourg)"))
    ADD_LANGUAGE(0x180c, 	_T("fr-MC"), 	_T("French (Monaco)"))
    ADD_LANGUAGE(0x0462, 	_T("fy-NL"), 	_T("Frisian (Netherlands)"))
    ADD_LANGUAGE(0x0456, 	_T("gl-ES"), 	_T("Galician"))
    ADD_LANGUAGE(0x0437, 	_T("ka-GE"), 	_T("Georgian"))
    ADD_LANGUAGE(0x0407, 	_T("de-DE"), 	_T("German (Germany)"))
    ADD_LANGUAGE(0x0807, 	_T("de-CH"), 	_T("German (Switzerland)"))
    ADD_LANGUAGE(0x0c07, 	_T("de-AT"), 	_T("German (Austria)"))
    ADD_LANGUAGE(0x1007, 	_T("de-LU"), 	_T("German (Luxembourg)"))
    ADD_LANGUAGE(0x1407, 	_T("de-LI"), 	_T("German (Liechtenstein)"))
    ADD_LANGUAGE(0x0408, 	_T("el-GR"), 	_T("Greek"))
    ADD_LANGUAGE(0x046f, 	_T("kl-GL"), 	_T("Greenlandic (Greenland)"))
    ADD_LANGUAGE(0x0447, 	_T("gu-IN"), 	_T("Gujarati"))
    ADD_LANGUAGE(0x0468, 	_T("ha-NG-Latn"), _T("Hausa (Nigeria)"))
    ADD_LANGUAGE(0x040d, 	_T("he-IL"), 	_T("Hebrew (Israel)"))
    ADD_LANGUAGE(0x0439, 	_T("hi-IN"), 	_T("Hindi (India)"))
    ADD_LANGUAGE(0x040e, 	_T("hu-HU"), 	_T("Hungarian (Hungary)"))
    ADD_LANGUAGE(0x040f, 	_T("is-IS"), 	_T("Icelandic (Iceland)"))
    ADD_LANGUAGE(0x0421, 	_T("id-ID"), 	_T("Indonesian"))
    ADD_LANGUAGE(0x045d, 	_T("iu-CA-Cans"), 	_T("Inuktitut (Canada, Syllabics)"))
    ADD_LANGUAGE(0x085d, 	_T("iu-CA-Latn"), 	_T("Inuktitut (Canada, Latin)"))
    ADD_LANGUAGE(0x083c, 	_T("ga-IE"), 	_T("Irish (Ireland)"))
    ADD_LANGUAGE(0x0434, 	_T("xh-ZA"), 	_T("isiXhosa/Xhosa (South Africa)"))
    ADD_LANGUAGE(0x0435, 	_T("zu-ZA"), 	_T("isiZulu/Zulu (South Africa)"))
    ADD_LANGUAGE(0x0410, 	_T("it-IT"), 	_T("Italian (Italy)"))
    ADD_LANGUAGE(0x0810, 	_T("it-CH"), 	_T("Italian (Switzerland)"))
    ADD_LANGUAGE(0x0411, 	_T("ja-JP"), 	_T("Japanese (Japan)"))
    ADD_LANGUAGE(0x044b, 	_T("kn-IN"), 	_T("Kannada"))
    ADD_LANGUAGE(0x043f, 	_T("kk-KZ"), 	_T("Kazakh (Kazakhstan)"))
    ADD_LANGUAGE(0x0453, 	_T("kh-KH"), 	_T("Khmer (Cambodia)"))
    ADD_LANGUAGE(0x0486, 	_T("qut-GT"), 	_T("K'iche (Guatemala)"))
    ADD_LANGUAGE(0x0487, 	_T("rw-RW"), 	_T("Kinyarwanda (Rwanda)"))
    ADD_LANGUAGE(0x0457, 	_T("kok-IN"), 	_T("Konkani"))
    ADD_LANGUAGE(0x0412, 	_T("ko-KR"), 	_T("Korean (Korea)"))
    ADD_LANGUAGE(0x0812, 	_T(""),		_T("Korean (Johab)"))
    ADD_LANGUAGE(0x0440, 	_T("ky-KG"), 	_T("Kyrgyz (Kyrgyzstan)"))
    ADD_LANGUAGE(0x0454, 	_T("lo-LA"), 	_T("Lao (Lao P.D.R.)"))
    ADD_LANGUAGE(0x0426, 	_T("lv-LV"), 	_T("Latvian (Latvia)"))
    ADD_LANGUAGE(0x0427, 	_T("lt-LT"), 	_T("Lithuanian (Lithuania)"))
    ADD_LANGUAGE(0x0827, 	_T(""),		_T("Lithuanian (Classic)"))
    ADD_LANGUAGE(0x082e, 	_T("wee-DE"), 	_T("Lower Sorbian (Germany)"))
    ADD_LANGUAGE(0x046e, 	_T("lb-LU"), 	_T("Luxembourgish (Luxembourg)"))
    ADD_LANGUAGE(0x042f, 	_T("mk-MK"), 	_T("Macedonian (FYROM)"))
    ADD_LANGUAGE(0x043e, 	_T("ms-MY"), 	_T("Malay (Malaysia)"))
    ADD_LANGUAGE(0x083e, 	_T("ms-BN"), 	_T("Malay (Brunei Darussalam)"))
    ADD_LANGUAGE(0x044c, 	_T("ml-IN"), 	_T("Malayalam (India)"))
    ADD_LANGUAGE(0x043a, 	_T("mt-MT"), 	_T("Maltese (Malta)"))
    ADD_LANGUAGE(0x0481, 	_T("mi-NZ"), 	_T("Maori (New Zealand)"))
    ADD_LANGUAGE(0x047a, 	_T("arn-CL"), 	_T("Mapudungun (Chile)"))
    ADD_LANGUAGE(0x044e, 	_T("mr-IN"), 	_T("Marathi (India)"))
    ADD_LANGUAGE(0x047c, 	_T("moh-CA"), 	_T("Mohawk (Canada)"))
    ADD_LANGUAGE(0x0450, 	_T("mn-MN"), 	_T("Mongolian (Mongolia)"))
    ADD_LANGUAGE(0x0850, 	_T("mn-CN"), 	_T("Mongolian (PRC)"))
    ADD_LANGUAGE(0x0461, 	_T("ne-NP"), 	_T("Nepali (Nepal)"))
    ADD_LANGUAGE(0x0414, 	_T("nb-NO"), 	_T("Norwegian (Bokmal)"))
    ADD_LANGUAGE(0x0814, 	_T("nn-NO"), 	_T("Norwegian (Nynorsk)"))
    ADD_LANGUAGE(0x0482, 	_T("oc-FR"), 	_T("Occitan (France)"))
    ADD_LANGUAGE(0x0448, 	_T("or-IN"), 	_T("Oriya (India)"))
    ADD_LANGUAGE(0x0463, 	_T("ps-AF"), 	_T("Pashto (Afghanistan)"))
    ADD_LANGUAGE(0x0429, 	_T("fa-IR"), 	_T("Persian (Iran)"))
    ADD_LANGUAGE(0x0415, 	_T("pl-PL"), 	_T("Polish (Poland)"))
    ADD_LANGUAGE(0x0416, 	_T("pt-BR"), 	_T("Portuguese (Brazil)"))
    ADD_LANGUAGE(0x0816, 	_T("pt-PT"), 	_T("Portuguese (Portugal)"))
    ADD_LANGUAGE(0x0446, 	_T("pa-IN"), 	_T("Punjabi (India)"))
    ADD_LANGUAGE(0x046b, 	_T("quz-BO"), 	_T("Quechua (Bolivia)"))
    ADD_LANGUAGE(0x086b, 	_T("quz-EC"), 	_T("Quechua (Ecuador)"))
    ADD_LANGUAGE(0x0c6b, 	_T("quz-PE"), 	_T("Quechua (Peru)"))
    ADD_LANGUAGE(0x0418, 	_T("ro-RO"), 	_T("Romanian (Romania)"))
    ADD_LANGUAGE(0x0417, 	_T("rm-CH"), 	_T("Romansh"))
    ADD_LANGUAGE(0x0419, 	_T("ru-RU"), 	_T("Russian (Russia)"))
    ADD_LANGUAGE(0x243b, 	_T("smn-FI"), 	_T("Sami (Inari, Finland)"))
    ADD_LANGUAGE(0x103b, 	_T("smj-NO"), 	_T("Sami (Lule, Norway)"))
    ADD_LANGUAGE(0x143b, 	_T("smj-SE"), 	_T("Sami (Lule, Sweden)"))
    ADD_LANGUAGE(0x043b, 	_T("se-NO"), 	_T("Sami (Northern, Norway)"))
    ADD_LANGUAGE(0x083b, 	_T("se-SE"), 	_T("Sami (Northern, Sweden)"))
    ADD_LANGUAGE(0x0c3b, 	_T("se-FI"), 	_T("Sami (Northern, Finland)"))
    ADD_LANGUAGE(0x203b, 	_T("sms-FI"), 	_T("Sami (Skolt, Finland)"))
    ADD_LANGUAGE(0x183b, 	_T("sma-NO"), 	_T("Sami (Southern, Norway)"))
    ADD_LANGUAGE(0x1c3b, 	_T("sma-SE"), 	_T("Sami (Southern, Sweden)"))
    ADD_LANGUAGE(0x044f, 	_T("sa-IN"), 	_T("Sanskrit (india)"))
    ADD_LANGUAGE(0x0c1a, 	_T("sr-SP-Cyrl"), 	_T("Serbian (Serbia and Montenegro, Cyrillic)"))
    ADD_LANGUAGE(0x1c1a, 	_T("sr-BA-Cyrl"), 	_T("Serbian (Bosnia, and Herzegovina, Cyrillic)"))
    ADD_LANGUAGE(0x081a, 	_T("sr-SP-Latn"), 	_T("Serbian (Serbia and Montenegro, Latin)"))
    ADD_LANGUAGE(0x181a, 	_T("sr-BA-Latn"), 	_T("Serbian (Bosnia, and Herzegovina, Latin)"))
    ADD_LANGUAGE(0x046c, 	_T("ns-ZA"), 	_T("Sesotho sa Leboa/Northern Sotho (South Africa)"))
    ADD_LANGUAGE(0x0432, 	_T("tn-ZA"), 	_T("Setswana/Tswana (South Africa)"))
    ADD_LANGUAGE(0x045b, 	_T("si-LK"), 	_T("Sinhala (Sri Lanka)"))
    ADD_LANGUAGE(0x041b, 	_T("sk-SK"), 	_T("Slovak (Slovakia)"))
    ADD_LANGUAGE(0x0424, 	_T("sl-SI"), 	_T("Slovenian (Slovenia)"))
    ADD_LANGUAGE(0x040a, 	_T("es-ES-ts"), 	_T("Spanish (Spain, Traditional Sort)"))
    ADD_LANGUAGE(0x080a, 	_T("es-MX"), 	_T("Spanish (Mexico)"))
    ADD_LANGUAGE(0x0c0a, 	_T("es-ES"), 	_T("Spanish (Spain, Modern Sort)"))
    ADD_LANGUAGE(0x100a, 	_T("es-GT"), 	_T("Spanish (Guatemala)"))
    ADD_LANGUAGE(0x140a, 	_T("es-CR"), 	_T("Spanish (Costa Rica)"))
    ADD_LANGUAGE(0x180a, 	_T("es-PA"), 	_T("Spanish (Panama)"))
    ADD_LANGUAGE(0x1c0a, 	_T("es-DO"), 	_T("Spanish (Dominican Republic)"))
    ADD_LANGUAGE(0x200a, 	_T("es-VE"), 	_T("Spanish (Venezuela)"))
    ADD_LANGUAGE(0x240a, 	_T("es-CO"), 	_T("Spanish (Colombia)"))
    ADD_LANGUAGE(0x280a, 	_T("es-PE"), 	_T("Spanish (Peru)"))
    ADD_LANGUAGE(0x2c0a, 	_T("es-AR"), 	_T("Spanish (Argentina)"))
    ADD_LANGUAGE(0x300a, 	_T("es-EC"), 	_T("Spanish (Ecuador)"))
    ADD_LANGUAGE(0x340a, 	_T("es-CL"), 	_T("Spanish (Chile)"))
    ADD_LANGUAGE(0x380a, 	_T("es-UR"), 	_T("Spanish (Uruguay)"))
    ADD_LANGUAGE(0x3c0a, 	_T("es-PY"), 	_T("Spanish (Paraguay)"))
    ADD_LANGUAGE(0x400a, 	_T("es-BO"), 	_T("Spanish (Bolivia)"))
    ADD_LANGUAGE(0x440a, 	_T("es-SV"), 	_T("Spanish (El Salvador)"))
    ADD_LANGUAGE(0x480a, 	_T("es-HN"), 	_T("Spanish (Honduras)"))
    ADD_LANGUAGE(0x4c0a, 	_T("es-NI"), 	_T("Spanish (Nicaragua)"))
    ADD_LANGUAGE(0x500a, 	_T("es-PR"), 	_T("Spanish (Puerto Rico)"))
    ADD_LANGUAGE(0x540a, 	_T("es-US"), 	_T("Spanish (United States)"))
    ADD_LANGUAGE(0x0441, 	_T("sw-KE"), 	_T("Swahili (Kenya)"))
    ADD_LANGUAGE(0x041d, 	_T("sv-SE"), 	_T("Swedish (Sweden)"))
    ADD_LANGUAGE(0x081d, 	_T("sv-FI"), 	_T("Swedish (Finland)"))
    ADD_LANGUAGE(0x045a, 	_T("syr-SY"), 	_T("Syriac (Syria)"))
    ADD_LANGUAGE(0x0428, 	_T("tg-TJ-Cyrl"), 	_T("Tajik (Tajikistan)"))
    ADD_LANGUAGE(0x085f, 	_T("ber-DZ"), 	_T("Tamazight(Algeria, Latin)"))
    ADD_LANGUAGE(0x0449, 	_T("ta-IN"), 	_T("Tamil"))
    ADD_LANGUAGE(0x0444, 	_T("tt-RU"), 	_T("Tatar (Russia)"))
    ADD_LANGUAGE(0x044a, 	_T("te-IN"), 	_T("Telugu (India)"))
    ADD_LANGUAGE(0x041e, 	_T("th-TH"), 	_T("Thai (Thailand)"))
    ADD_LANGUAGE(0x0451, 	_T("bo-CN"), 	_T("Tibetan (PRC)"))
    ADD_LANGUAGE(0x0851, 	_T("bo-BT"), 	_T("Tibetan (Bhutan)"))
    ADD_LANGUAGE(0x041f, 	_T("tr-TR"), 	_T("Turkish (Turkey)"))
    ADD_LANGUAGE(0x0442, 	_T("tk-TM"), 	_T("Turkmen (Turkmenistan)"))
    ADD_LANGUAGE(0x0480, 	_T("ug-CN"), 	_T("Uighur (PRC)"))
    ADD_LANGUAGE(0x0422, 	_T("uk-UA"), 	_T("Ukrainian (Ukraine)"))
    ADD_LANGUAGE(0x042e, 	_T("wen-DE"), 	_T("Upper Sorbian (Germany)"))
    ADD_LANGUAGE(0x0420, 	_T("ur-PK"), 	_T("Urdu (Pakistan)"))
    ADD_LANGUAGE(0x0820, 	_T("tr-IN"), 	_T("Urdu (India)"))
    ADD_LANGUAGE(0x0443, 	_T("uz-UZ-Latn"), 	_T("Uzbek (Uzbekistan, Latin)"))
    ADD_LANGUAGE(0x0843, 	_T("uz-UZ-Cyrl"), 	_T("Uzbek (Uzbekistan, Cyrillic)"))
    ADD_LANGUAGE(0x042a, 	_T("vi-VN"), 	_T("Vietnamese"))
    ADD_LANGUAGE(0x0452, 	_T("cy-GB"), 	_T("Welsh (United Kingdom)"))
    ADD_LANGUAGE(0x0488, 	_T("wo-SN"), 	_T("Wolof (Senegal)"))
    ADD_LANGUAGE(0x0485, 	_T("sah-RU"), 	_T("Yakut (Russia)"))
    ADD_LANGUAGE(0x0478, 	_T("ii-CN"), 	_T("Yi (PRC)"))
    ADD_LANGUAGE(0x046a, 	_T("yo-NG"), 	_T("Yoruba (Nigeria)"))

#if 0
    ADD_ENCODING(_T("Unicode UTF-8"),                   _T("utf-8"))
    ADD_ENCODING(_T("ISO Latin 1 (West European)"),     _T("iso-8859-1"))
    ADD_ENCODING(_T("ISO Latin 2 (East European)"),     _T("iso-8859-2"))
    ADD_ENCODING(_T("ISO Latin 3 (South European)"),    _T("iso-8859-3"))
    ADD_ENCODING(_T("ISO Latin 4 (North European)"),    _T("iso-8859-4"))
    ADD_ENCODING(_T("ISO Cyrillic"),                    _T("iso-8859-5"))
    ADD_ENCODING(_T("ISO Arabic"),                      _T("iso-8859-6"))
    ADD_ENCODING(_T("ISO Greek"),                       _T("iso-8859-7"))
    ADD_ENCODING(_T("ISO Hebrew"),                      _T("iso-8859-8"))
    ADD_ENCODING(_T("ISO Latin 5 (Turkish)"),           _T("iso-8859-9"))
    ADD_ENCODING(_T("ISO Latin 6 (Nordic)"),            _T("iso-8859-10"))
    ADD_ENCODING(_T("ISO Thai"),                        _T("iso-8859-11"))
    ADD_ENCODING(_T("ISO Latin 7 (Baltic)"),            _T("iso-8859-13"))
    ADD_ENCODING(_T("ISO Latin 8 (Celtic)"),            _T("iso-8859-14"))
    ADD_ENCODING(_T("ISO Latin 9"),                     _T("iso-8859-15"))

    ADD_ENCODING(_T("Windows 437 (Original)"),          _T("windows-437"))
    ADD_ENCODING(_T("Windows 850 (Latin 1)"),           _T("windows-850"))
    ADD_ENCODING(_T("Windows 852 (Latin 2)"),           _T("windows-852"))
    ADD_ENCODING(_T("Windows 855 (Cyrillic)"),          _T("windows-855"))
    ADD_ENCODING(_T("Windows 856 (Cyrillic)"),          _T("windows-856"))
    ADD_ENCODING(_T("Windows 874 (Thai)"),              _T("windows-874"))
    ADD_ENCODING(_T("Windows 932 (Japanese)"),          _T("windows-932"))
    ADD_ENCODING(_T("Windows 936 (Simplified Chinese)"),_T("windows-936"))
    ADD_ENCODING(_T("Windows 949 (Korean)"),            _T("windows-949"))
    ADD_ENCODING(_T("Windows 950 (Traditional Chinese)"),_T("windows-950"))

    ADD_ENCODING(_T("Windows 1250 (East European)"),    _T("windows-1250"))
    ADD_ENCODING(_T("Windows 1251 (Cyrillic)"),         _T("windows-1251"))
    ADD_ENCODING(_T("Windows 1252 (West European)"),    _T("windows-1252"))
    ADD_ENCODING(_T("Windows 1253 (Greek)"),            _T("windows-1253"))
    ADD_ENCODING(_T("Windows 1254 (Turkish)"),          _T("windows-1254"))
    ADD_ENCODING(_T("Windows 1255 (Hebrew)"),           _T("windows-1255"))
    ADD_ENCODING(_T("Windows 1256 (Arabic)"),           _T("windows-1256"))
    ADD_ENCODING(_T("Windows 1257 (Baltic)"),           _T("windows-1257"))
    ADD_ENCODING(_T("Windows 1258 (Vietnamese)"),       _T("windows-1258"))

    ADD_ENCODING(_T("US ASCII"),                        _T("us-ascii"))

    ADD_ENCODING(_T("KOI8 (Russian)"),                  _T("koi8-r"))
    ADD_ENCODING(_T("KOI8 (Ukrainian)"),                _T("koi8-r-u")) // ?
#endif

}

/// Clear arrays
void wxEncodingEnumerator::CleanUp()
{
    sm_WindowsCharsetNames.Clear();
    sm_WindowsCharsetCodes.Clear();
    sm_WindowsLanguageNames.Clear();
    sm_WindowsLanguageCodes.Clear();
}

/// Returns the number of display and canonical encoding names
size_t wxEncodingEnumerator::GetEncodingNamesCount()
{
    return wxFontMapper::Get()->GetSupportedEncodingsCount();
}

/// Returns the encoding names for display
wxArrayString wxEncodingEnumerator::GetEncodingNames()
{
    wxArrayString names;
    size_t i;
    size_t maxEncoding = GetEncodingNamesCount();

    for (i = 0; i < maxEncoding; i++)
    {
        wxFontEncoding encoding = wxFontMapper::Get()->GetEncoding(i);
        wxString encodingName = wxFontMapper::Get()->GetEncodingName(encoding);
        if (!encodingName.IsEmpty())
            names.Add(encodingName);
    }
    return names;
}

/// Returns the canonical encoding names
wxArrayString wxEncodingEnumerator::GetEncodingDescriptions()
{
    wxArrayString descriptions;
    size_t i;
    size_t maxEncoding = GetEncodingNamesCount();

    for (i = 0; i < maxEncoding; i++)
    {
        wxFontEncoding encoding = wxFontMapper::Get()->GetEncoding(i);
        wxString encodingDescription = wxFontMapper::Get()->GetEncodingDescription(encoding);
        if (!encodingDescription.IsEmpty())
            descriptions.Add(encodingDescription);
    }
    return descriptions;
}

wxString wxEncodingEnumerator::GetEncodingDescriptionForName(const wxString& name)
{
    wxFontEncoding encoding = wxFontMapper::Get()->GetEncodingFromName(name);
    if (encoding != wxFONTENCODING_MAX)
    {
        wxString description = wxFontMapper::Get()->GetEncodingDescription(encoding);
        return description;
    }
    return wxEmptyString;
}

wxString wxEncodingEnumerator::GetEncodingNameForDescription(const wxString& description)
{
    size_t i;
    size_t maxEncoding = GetEncodingNamesCount();

    for (i = 0; i < maxEncoding; i++)
    {
        wxFontEncoding encoding = wxFontMapper::Get()->GetEncoding(i);
        wxString encodingDescription = wxFontMapper::Get()->GetEncodingDescription(encoding);
        if (!encodingDescription.IsEmpty() && encodingDescription == description)
            return wxFontMapper::Get()->GetEncodingName(encoding);
    }
    return wxEmptyString;
}

/// Find the wxFontMapper index (but not wxFontEncoding) for the given encoding
size_t wxEncodingEnumerator::FindEncodingForName(const wxString& name)
{
    size_t i;
    size_t maxEncoding = GetEncodingNamesCount();
    wxFontEncoding encoding = wxFontMapper::Get()->GetEncodingFromName(name);
    if (name == wxT("default"))
        encoding = wxFONTENCODING_DEFAULT;

    for (i = 0; i < maxEncoding; i++)
    {
        wxFontEncoding encoding2 = wxFontMapper::Get()->GetEncoding(i);
        if (encoding2 == encoding)
            return i;
    }
    return 0;
}

wxString wxEncodingEnumerator::GetEncodingName(size_t i)
{
    wxFontEncoding encoding = wxFontMapper::Get()->GetEncoding(i);
    return wxFontMapper::Get()->GetEncodingName(encoding);
}

wxString wxEncodingEnumerator::GetEncodingDescription(size_t i)
{
    wxFontEncoding encoding = wxFontMapper::Get()->GetEncoding(i);
    return wxFontMapper::Get()->GetEncodingDescription(encoding);
}

size_t wxEncodingEnumerator::GetWindowsCharsetCount()
{
    return sm_WindowsCharsetNames.GetCount();
}

wxArrayString wxEncodingEnumerator::GetWindowsCharsetNames()
{
    return sm_WindowsCharsetNames;
}

wxArrayInt wxEncodingEnumerator::GetWindowsCharsetCodes()
{
    return sm_WindowsCharsetCodes;
}

wxString wxEncodingEnumerator::GetWindowsCharsetName(size_t i)
{
    return sm_WindowsCharsetNames[i];
}

int wxEncodingEnumerator::GetWindowsCharsetCode(size_t i)
{
    return sm_WindowsCharsetCodes[i];
}

// Get the index for name or code
int wxEncodingEnumerator::FindWindowsCharsetForName(const wxString& name)
{
    size_t charsetCount = GetWindowsCharsetCount();
    size_t i;
    for (i = 0; i < charsetCount; i++)
    {
        if (sm_WindowsCharsetNames[i] == name)
            return i;
    }
    return wxNOT_FOUND;
}

int wxEncodingEnumerator::FindWindowsCharsetForCode(int code)
{
    size_t charsetCount = GetWindowsCharsetCount();
    size_t i;
    for (i = 0; i < charsetCount; i++)
    {
        if (sm_WindowsCharsetCodes[i] == code)
            return i;
    }
    return wxNOT_FOUND;
}

// Get the index for the given windows language
int wxEncodingEnumerator::FindWindowsLanguage(int lang)
{
    size_t charsetCount = sm_WindowsLanguageCodes.GetCount();
    size_t i;
    for (i = 0; i < charsetCount; i++)
    {
        if (sm_WindowsLanguageCodes[i] == lang)
            return (int) i;
    }
    return wxNOT_FOUND;
}

int wxEncodingEnumerator::GetDefaultWindowsCharsetCode()
{
    return 0;
}

// Get the wxWidgets encoding name for charset
wxString wxEncodingEnumerator::GetEncodingForWindowsCharsetCode(int code)
{
    int index = FindWindowsCharsetForCode(code);
    if (index != wxNOT_FOUND)
        return sm_WindowsCharsetEquivalentEncoding[index];
    else
        return wxEmptyString;
}

// Get the wxWidgets encoding name for language code
// Completely wrong: different indexes
#if 0
wxString wxEncodingEnumerator::GetEncodingForWindowsLanguage(int lang)
{
    int index = FindWindowsLanguage(code);
    if (index != wxNOT_FOUND && index < (int) sm_WindowsCharsetEquivalentEncoding.GetCount())
        return sm_WindowsCharsetEquivalentEncoding[index];
    else
        return wxEmptyString;
}
#endif

wxArrayString wxEncodingEnumerator::GetWindowsLanguageNames()
{
    return sm_WindowsLanguageNames;
}

wxArrayInt wxEncodingEnumerator::GetWindowsLanguageCodes()
{
    return sm_WindowsLanguageCodes;
}

wxArrayString wxEncodingEnumerator::GetWindowsLanguageISOCodes()
{
    return sm_WindowsLanguageISOCodes;
}

wxString wxEncodingEnumerator::GetWindowsLanguageName(size_t i)
{
    return sm_WindowsLanguageNames[i];
}

wxString wxEncodingEnumerator::GetWindowsLanguageISOCode(size_t i)
{
    return sm_WindowsLanguageISOCodes[i];
}

int wxEncodingEnumerator::GetWindowsLanguageCode(size_t i)
{
    return sm_WindowsLanguageCodes[i];
}

size_t wxEncodingEnumerator::GetWindowsLanguageCount()
{
    return sm_WindowsLanguageNames.GetCount();
}

int wxEncodingEnumerator::GetDefaultWindowsLanguageCode()
{
    return 0x0809;
}

int wxEncodingEnumerator::FindWindowsLanguageForName(const wxString& name)
{
    size_t i;
    for (i = 0; i < GetWindowsLanguageCount(); i++)
    {
        if (sm_WindowsLanguageNames[i] == name)
            return i;
    }
    return wxNOT_FOUND;
}

int wxEncodingEnumerator::FindWindowsLanguageCodeForName(const wxString& name)
{
    size_t i;
    for (i = 0; i < GetWindowsLanguageCount(); i++)
    {
        if (sm_WindowsLanguageNames[i] == name || sm_WindowsLanguageISOCodes[i] == name)
            return sm_WindowsLanguageCodes[i];
    }

    // Find the first ISO code that matches
    if (name.Find(wxT("-")) == wxNOT_FOUND)
    {
        wxString n(name + wxT("-*"));
        for (i = 0; i < GetWindowsLanguageCount(); i++)
        {
            if (sm_WindowsLanguageISOCodes[i].Matches(n))
                return sm_WindowsLanguageCodes[i];
        }
    }

    return wxNOT_FOUND;
}

int wxEncodingEnumerator::FindWindowsLanguageForCode(int code)
{
    size_t i;
    for (i = 0; i < GetWindowsLanguageCount(); i++)
    {
        if (sm_WindowsLanguageCodes[i] == code)
            return i;
    }
    return wxNOT_FOUND;
}
