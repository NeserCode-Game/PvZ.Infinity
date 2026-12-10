#include "LanguageSettings.h"

namespace Pvzp
{
std::filesystem::path FindRepositoryRoot(const std::filesystem::path& theStartPath)
{
	std::error_code anError;
	std::filesystem::path aDirectory = std::filesystem::absolute(theStartPath, anError);
	if (anError)
		return {};
	anError.clear();
	if (!std::filesystem::is_directory(aDirectory, anError))
		aDirectory = aDirectory.parent_path();

	for (;;)
	{
		anError.clear();
		if (std::filesystem::is_regular_file(aDirectory / ".git", anError) ||
			(!anError && std::filesystem::is_directory(aDirectory / ".git", anError)))
			return aDirectory;
		const std::filesystem::path aParent = aDirectory.parent_path();
		if (aParent == aDirectory)
			return {};
		aDirectory = aParent;
	}
}

GameLanguage GetLanguageFromResourcePath(const std::filesystem::path& theResourcePath)
{
	std::error_code anError;
	const std::filesystem::path aCanonical = std::filesystem::absolute(theResourcePath, anError).lexically_normal();
	if (!anError && aCanonical.filename() == "zh_CN")
		return GameLanguage::Chinese;
	return GameLanguage::English;
}

std::string GameLanguageToRegistry(GameLanguage theLanguage)
{
    return theLanguage == GameLanguage::Chinese ? "zh" : "en";
}

bool RegistryToGameLanguage(const std::string& theValue, GameLanguage* theLanguage)
{
    if (theLanguage == nullptr)
        return false;
    if (theValue == "zh")
    {
        *theLanguage = GameLanguage::Chinese;
        return true;
    }
    if (theValue == "en")
    {
        *theLanguage = GameLanguage::English;
        return true;
    }
    return false;
}

const char* GameLanguageButtonLabel(GameLanguage theLanguage)
{
    return theLanguage == GameLanguage::Chinese ? "zh-CN" : "en-US";
}

const char* GameLanguageSwitchDialogTitle(GameLanguage theLanguage)
{
    return theLanguage == GameLanguage::Chinese ? "切换语言" : "Switch Language";
}

const char* GameLanguageSwitchDialogBody(GameLanguage theLanguage)
{
    return theLanguage == GameLanguage::Chinese
        ? "确认切换语言并重启游戏？"
        : "Switch language and restart the game?";
}

const char* GameLanguageDebugNoticeBody(GameLanguage theLanguage)
{
    return theLanguage == GameLanguage::Chinese
        ? "已保存语言设置，调试模式下请手动重启以生效。"
        : "Language saved. Restart the game manually when debugging.";
}

const char* GameLanguageRestartErrorBody(GameLanguage theLanguage)
{
    return theLanguage == GameLanguage::Chinese
        ? "无法以所选语言重启。"
        : "Could not restart with the selected language.";
}

GameLanguage GetConfiguredLanguage(const std::string& theValue)
{
    GameLanguage aLanguage = GameLanguage::English;
    return RegistryToGameLanguage(theValue, &aLanguage) ? aLanguage : GameLanguage::English;
}

std::filesystem::path GetLanguageResourceRoot(GameLanguage theLanguage, const std::filesystem::path& theRepositoryRoot)
{
    if (theLanguage == GameLanguage::Chinese)
        return theRepositoryRoot / "zh_CN";
    return theRepositoryRoot / "pak";
}

bool IsValidResourceRoot(const std::filesystem::path& theRoot)
{
    std::error_code anError;
    return std::filesystem::is_regular_file(theRoot / "main.pak", anError) && !anError;
}
}
