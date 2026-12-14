#include "text.h"

static u64 s_textLanguageCode = 0;

// [한국어 패치] 원본은 시스템 언어 감지가 주석 처리되어 있어 항상 영어로만 표시됩니다.
// 이 패치판은 시스템 언어 설정과 관계없이 항상 한국어 문자열을 사용합니다.
// 한국어 번역이 없는 문자열은 textGetString()에서 영어로 자동 대체됩니다.
#ifdef __SWITCH__
static int s_textLang = SetLanguage_KO;
#else
static int s_textLang = 7; // STR_KO 인덱스 (language.c 참고)
#endif

Result textInit(void) {
    #ifdef __SWITCH__
    SetLanguage Language=SetLanguage_ENUS;

    s_textLang = SetLanguage_KO;

    Result rc = setInitialize();
    if (R_SUCCEEDED(rc)) rc = setGetSystemLanguage(&s_textLanguageCode);
    if (R_SUCCEEDED(rc)) rc = setMakeLanguage(s_textLanguageCode, &Language);
    //if (R_SUCCEEDED(rc) && Language < 17) s_textLang = Language;//TODO: Re-enable this once language.c supports all used languages.
    setExit();
    if (R_FAILED(rc)) return rc;
    #else
    s_textLang = 7;
    #endif

    return 0;
}

int textGetLang(void) {
    return s_textLang;
}

const char* textGetString(StrId id) {
    const char* str = g_strings[id][s_textLang];
    #ifdef __SWITCH__
    if (!str) str = g_strings[id][SetLanguage_ENUS];
    #else                              
    if (!str) str = g_strings[id][1];
    #endif
    return str;
}

u64 textGetLanguageCode(void) {
    return s_textLanguageCode;
}
