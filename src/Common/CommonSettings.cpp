#include "./CommonSettings.hpp"


Settings::Settings(int argc, char* argv[]){
  CLI::App cli11_instance;
  cli11_instance.add_flag("-v, --verbose", this->Bverbose, "enable verbosity");
  cli11_instance.add_option("-i, --input", this->A424FilesDir, "input Arinc424 file");
  cli11_instance.add_option("-o, --output", this->outName, "name of output file");
  cli11_instance.add_flag("-B, --bigendian", this->genBigE, "generate Big-endian database");
  cli11_instance.add_flag("-b, --littleendian", this->genLitE, "generate Little-endian database");
  cli11_instance.add_option("-l, --log", this->logPath, "log file");
  try{
    cli11_instance.parse(argc, argv);
    if (argc < 2){
      throw CLI::CallForHelp();
    }
    this->valid = true;
  }
  catch (const CLI::Error &e){
    std::cout << cli11_instance.help();
  }
}

Settings::~Settings(){}


std::string Settings::GetStringSetting(SETTINGS_STRING strSetting){
  switch (strSetting){
  case A424_DIRECTORY:
    return this->A424FilesDir;
  case OUTPUT_PATH:
    return this->outName;
  default:
    return std::string("");
  } 
};

bool Settings::GetBoolSetting(SETTINGS_BOOL boolSetting){
  switch (boolSetting)
  {
  case VERBOSITY:
    return this->Bverbose;
  case VALIDITY:
    return this->valid;
  case MAKE_BIGE_DB:
    return this->genBigE;
  case MAKE_LITE_DB:
    return this-> genLitE;
  default:
    return false;
  }
}