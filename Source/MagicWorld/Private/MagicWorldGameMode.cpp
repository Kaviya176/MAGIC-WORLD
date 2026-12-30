#include "MagicWorldGameMode.h"
#include "MagicWorldCharacter.h"

AMagicWorldGameMode::AMagicWorldGameMode()
{
    DefaultPawnClass = AMagicWorldCharacter::StaticClass();
}
