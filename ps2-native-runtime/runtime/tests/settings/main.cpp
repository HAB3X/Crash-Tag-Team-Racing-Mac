// Where the settings folder is made: RecompLauncher's folder (RECOMPLAUNCHER_DATA) when it's given, else the usual place.
// Built when asked, `ninja ps2_settings_folder`. It needs no disc: ps2_main makes the folder before it opens the disc.
#include "ps2/runtime.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace fs = std::filesystem;

namespace
{
int g_failures = 0;

void Check(bool good, const std::string& what)
{
    if (!good)
    {
        fprintf(stderr, "FAILED: %s\n", what.c_str());
        g_failures++;
    }
}

// ps2_main with a disc that isn't there, in a process of its own (its options last as long as the process)
void Start(const fs::path& home, const char* launcherData, std::vector<std::string> more = {})
{
    pid_t child = fork();
    if (child == 0)
    {
        setenv("HOME", home.c_str(), 1);
        if (launcherData != nullptr)
        {
            setenv("RECOMPLAUNCHER_DATA", launcherData, 1);
        }
        else
        {
            unsetenv("RECOMPLAUNCHER_DATA");
        }
        static Ps2GameInfo game = {};
        game.title = "Test Game (USA)";
        game.executable = "SLUS_000.00";
        game.folder = "Test Game";
        std::vector<std::string> words = {"test", "--headless", "--disc", (home / "none.iso").string()};
        words.insert(words.end(), more.begin(), more.end());
        std::vector<char*> arguments;
        for (std::string& word : words)
        {
            arguments.push_back(word.data());
        }
        _exit(ps2_main(static_cast<int>(arguments.size()), arguments.data(), &game));
    }
    int status = 0;
    bool ended = child > 0 && waitpid(child, &status, 0) == child;
    Check(ended && WIFEXITED(status) && WEXITSTATUS(status) == 1, "a missing disc ends the program with 1");
}

bool HasSettings(const fs::path& folder) { return fs::exists(folder / "options.txt"); }
}

int main()
{
    std::string pattern = (fs::temp_directory_path() / "ps2-settings-XXXXXX").string();
    if (mkdtemp(pattern.data()) == nullptr)
    {
        perror("mkdtemp");
        return 1;
    }
    const fs::path work = pattern;
    auto usual = [&](const char* home) { return work / home / "Library/Application Support"; };

    Start(work / "plain", nullptr);
    Check(HasSettings(usual("plain") / "Test Game"), "no variable: the usual folder");

    Start(work / "empty", "");
    Check(HasSettings(usual("empty") / "Test Game"), "an empty variable: the usual folder");

    // An older settings folder of the player's own is left where it is
    const fs::path older = usual("launched") / "PS2 Native Runtime/SLUS_000.00";
    fs::create_directories(older);
    Start(work / "launched", (work / "data").c_str());
    Check(HasSettings(work / "data/Test Game"), "the variable: RecompLauncher's folder");
    Check(!fs::exists(usual("launched") / "Test Game"), "the variable: nothing made in the usual folder");
    Check(fs::exists(older), "the variable: the older folder not moved");

    Start(work / "option", (work / "unused").c_str(), {"--settings", (work / "chosen").string()});
    Check(HasSettings(work / "chosen"), "--settings wins over the variable");
    Check(!fs::exists(work / "unused"), "--settings: nothing made in RecompLauncher's folder");

    fs::remove_all(work);
    printf("settings folder: %s\n", g_failures == 0 ? "ok" : "failed");
    return g_failures == 0 ? 0 : 1;
}
