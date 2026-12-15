#include "MobaData.h"

#define LOCTEXT_NAMESPACE "FMobaDataModule"

DEFINE_LOG_CATEGORY(LogMobaData);

void FMobaDataModule::StartupModule()
{
	
}

void FMobaDataModule::ShutdownModule()
{

}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FMobaDataModule, MobaData)