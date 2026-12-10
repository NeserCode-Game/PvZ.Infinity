#ifndef PVZP_LANGUAGESETTINGS_H
#define PVZP_LANGUAGESETTINGS_H

#include <filesystem>
#include <string>

namespace Pvzp
{
enum class GameLanguage
{
    English,
    Chinese
};

std::filesystem::path FindRepositoryRoot(const std::filesystem::path& theStartPath);
GameLanguage GetLanguageFromResourcePath(const std::filesystem::path& theResourcePath);
std::string GameLanguageToRegistry(GameLanguage theLanguage);
bool RegistryToGameLanguage(const std::string& theValue, GameLanguage* theLanguage);
const char* GameLanguageButtonLabel(GameLanguage theLanguage);
const char* GameLanguageSwitchDialogTitle(GameLanguage theLanguage);
const char* GameLanguageSwitchDialogBody(GameLanguage theLanguage);
const char* GameLanguageDebugNoticeBody(GameLanguage theLanguage);
const char* GameLanguageRestartErrorBody(GameLanguage theLanguage);
GameLanguage GetConfiguredLanguage(const std::string& theValue);
std::filesystem::path GetLanguageResourceRoot(GameLanguage theLanguage, const std::filesystem::path& theRepositoryRoot);
bool IsValidResourceRoot(const std::filesystem::path& theRoot);
}

#endif
