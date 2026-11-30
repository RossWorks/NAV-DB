#include "./StdDb/StdDb.hpp"
#include "./Common/CommonSettings.hpp"

int main(int argc, char* argv[]){
  Settings MySettings(argc, argv);
  StdDb MyStdDb;
  if (!MySettings.GetBoolSetting(VALIDITY)){
    return -1;
  }
  MyStdDb.StdDbInitialization(true, MySettings.GetStringSetting(A424_DIRECTORY));
  if (MySettings.GetBoolSetting(MAKE_BIGE_DB)){
    MyStdDb.BuildStdDB(MySettings.GetStringSetting(OUTPUT_PATH), false);
  }
  if (MySettings.GetBoolSetting(MAKE_LITE_DB)){
    MyStdDb.BuildStdDB(MySettings.GetStringSetting(OUTPUT_PATH), true);
  }
  return 0;
}
