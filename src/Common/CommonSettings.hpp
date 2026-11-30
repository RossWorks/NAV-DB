#ifndef COMMON_SETTING_HPP
#define COMMON_SETTING_HPP

#include <string>
#include <iostream>
#include <fstream>
#include <stdint.h>
#include <CLI/CLI.hpp>

enum SETTINGS_BOOL{
  VERBOSITY,
  VALIDITY,
  MAKE_BIGE_DB,
  MAKE_LITE_DB
};

enum SETTINGS_STRING{
  A424_DIRECTORY,
  OUTPUT_PATH
};

class Settings{
private:
  bool Bverbose = false, valid = false;
  bool genLitE = false, genBigE = false;
  std::string A424FilesDir;
  std::string outName;
  std::string logPath;
public:
  Settings(int argc, char* argv[]);
  ~Settings();
  std::string GetStringSetting(SETTINGS_STRING strSetting);
  bool GetBoolSetting(SETTINGS_BOOL boolSetting);
};

#endif
