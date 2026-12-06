#include "Chacter/character.h"
#include "Chacter/james_skeleton.h"
#include "Chacter/maria_skeleton.h"

void sh_PJMS_SetUntouchUpper(shSkelton* stp) {
    stp[JamesSkeleton_LeftHand].untouchable         = (void*) 1;
    stp[JamesSkeleton_RightSleeve].untouchable      = (void*) 1;
    stp[JamesSkeleton_RightCuff].untouchable        = (void*) 1;
    stp[JamesSkeleton_LeftCuff].untouchable         = (void*) 1;
    stp[JamesSkeleton_LeftWrist].untouchable        = (void*) 1;
    stp[JamesSkeleton_RightWrist].untouchable       = (void*) 1;
    stp[JamesSkeleton_LowerRightElbow].untouchable  = (void*) 1;
    stp[JamesSkeleton_LowerLeftElbow].untouchable   = (void*) 1;
    stp[JamesSkeleton_UpperRightElbow].untouchable  = (void*) 1;
    stp[JamesSkeleton_UpperLeftElbow].untouchable   = (void*) 1;
    stp[JamesSkeleton_RightShoulder].untouchable    = (void*) 1;
    stp[JamesSkeleton_LeftShoulder].untouchable     = (void*) 1;
    stp[JamesSkeleton_RightEye].untouchable         = (void*) 1;
    stp[JamesSkeleton_Jaw].untouchable              = (void*) 1;
    stp[JamesSkeleton_LeftEye].untouchable          = (void*) 1;
    stp[JamesSkeleton_RightShoulderTop].untouchable = (void*) 1;
    stp[JamesSkeleton_LeftShoulderTop].untouchable  = (void*) 1;
    stp[JamesSkeleton_Head].untouchable             = (void*) 1;
    stp[JamesSkeleton_UpperRightJacket].untouchable = (void*) 1;
    stp[JamesSkeleton_UpperLeftJacket].untouchable  = (void*) 1;
    stp[JamesSkeleton_RightCollar].untouchable      = (void*) 1;
    stp[JamesSkeleton_LeftCollar].untouchable       = (void*) 1;
    stp[JamesSkeleton_Neck].untouchable             = (void*) 1;
    stp[JamesSkeleton_Chest].untouchable            = (void*) 1;
    stp[JamesSkeleton_Torso].untouchable            = (void*) 1;
    stp[JamesSkeleton_UpperRoot].untouchable        = (void*) 1;
}

void sh_PJMS_SetUntouchUnder(shSkelton* stp) {
    stp[JamesSkeleton_RightFoot].untouchable         = (void*) 1;
    stp[JamesSkeleton_LeftFoot].untouchable          = (void*) 1;
    stp[JamesSkeleton_RightAnkle].untouchable        = (void*) 1;
    stp[JamesSkeleton_LeftAnkle].untouchable         = (void*) 1;
    stp[JamesSkeleton_RightBottomJacket].untouchable = (void*) 1;
    stp[JamesSkeleton_LeftBottomJacket].untouchable  = (void*) 1;
    stp[JamesSkeleton_CenterRightJacket].untouchable = (void*) 1;
    stp[JamesSkeleton_CenterLeftJacket].untouchable  = (void*) 1;
    stp[JamesSkeleton_LowerRightKnee].untouchable    = (void*) 1;
    stp[JamesSkeleton_LowerLeftKnee].untouchable     = (void*) 1;
    stp[JamesSkeleton_UpperRightKnee].untouchable    = (void*) 1;
    stp[JamesSkeleton_UpperLeftKnee].untouchable     = (void*) 1;
    stp[JamesSkeleton_RightHip].untouchable          = (void*) 1;
    stp[JamesSkeleton_LeftHip].untouchable           = (void*) 1;
    stp[JamesSkeleton_LowerRoot].untouchable         = (void*) 1;
}

void sh_PJMS_ResetUntouchUpper(shSkelton* stp) {
    stp[JamesSkeleton_LeftHand].untouchable         = (void*) 0;
    stp[JamesSkeleton_RightSleeve].untouchable      = (void*) 0;
    stp[JamesSkeleton_RightCuff].untouchable        = (void*) 0;
    stp[JamesSkeleton_LeftCuff].untouchable         = (void*) 0;
    stp[JamesSkeleton_LeftWrist].untouchable        = (void*) 0;
    stp[JamesSkeleton_RightWrist].untouchable       = (void*) 0;
    stp[JamesSkeleton_LowerRightElbow].untouchable  = (void*) 0;
    stp[JamesSkeleton_LowerLeftElbow].untouchable   = (void*) 0;
    stp[JamesSkeleton_UpperRightElbow].untouchable  = (void*) 0;
    stp[JamesSkeleton_UpperLeftElbow].untouchable   = (void*) 0;
    stp[JamesSkeleton_RightShoulder].untouchable    = (void*) 0;
    stp[JamesSkeleton_LeftShoulder].untouchable     = (void*) 0;
    stp[JamesSkeleton_RightEye].untouchable         = (void*) 0;
    stp[JamesSkeleton_Jaw].untouchable              = (void*) 0;
    stp[JamesSkeleton_LeftEye].untouchable          = (void*) 0;
    stp[JamesSkeleton_RightShoulderTop].untouchable = (void*) 0;
    stp[JamesSkeleton_LeftShoulderTop].untouchable  = (void*) 0;
    stp[JamesSkeleton_Head].untouchable             = (void*) 0;
    stp[JamesSkeleton_UpperRightJacket].untouchable = (void*) 0;
    stp[JamesSkeleton_UpperLeftJacket].untouchable  = (void*) 0;
    stp[JamesSkeleton_RightCollar].untouchable      = (void*) 0;
    stp[JamesSkeleton_LeftCollar].untouchable       = (void*) 0;
    stp[JamesSkeleton_Neck].untouchable             = (void*) 0;
    stp[JamesSkeleton_Chest].untouchable            = (void*) 0;
    stp[JamesSkeleton_Torso].untouchable            = (void*) 0;
    stp[JamesSkeleton_UpperRoot].untouchable        = (void*) 0;
}

void sh_PJMS_ResetUntouchUnder(shSkelton* stp) {
    stp[JamesSkeleton_RightFoot].untouchable         = (void*) 0;
    stp[JamesSkeleton_LeftFoot].untouchable          = (void*) 0;
    stp[JamesSkeleton_RightAnkle].untouchable        = (void*) 0;
    stp[JamesSkeleton_LeftAnkle].untouchable         = (void*) 0;
    stp[JamesSkeleton_RightBottomJacket].untouchable = (void*) 0;
    stp[JamesSkeleton_LeftBottomJacket].untouchable  = (void*) 0;
    stp[JamesSkeleton_CenterRightJacket].untouchable = (void*) 0;
    stp[JamesSkeleton_CenterLeftJacket].untouchable  = (void*) 0;
    stp[JamesSkeleton_LowerRightKnee].untouchable    = (void*) 0;
    stp[JamesSkeleton_LowerLeftKnee].untouchable     = (void*) 0;
    stp[JamesSkeleton_UpperRightKnee].untouchable    = (void*) 0;
    stp[JamesSkeleton_UpperLeftKnee].untouchable     = (void*) 0;
    stp[JamesSkeleton_RightHip].untouchable          = (void*) 0;
    stp[JamesSkeleton_LeftHip].untouchable           = (void*) 0;
    stp[JamesSkeleton_LowerRoot].untouchable         = (void*) 0;
}

void mizSetUntouchWithoutKnee(shSkelton* stp) {
    stp[JamesSkeleton_LeftHand].untouchable          = (void*) 1;
    stp[JamesSkeleton_RightSleeve].untouchable       = (void*) 1;
    stp[JamesSkeleton_RightCuff].untouchable         = (void*) 1;
    stp[JamesSkeleton_LeftCuff].untouchable          = (void*) 1;
    stp[JamesSkeleton_LeftWrist].untouchable         = (void*) 1;
    stp[JamesSkeleton_RightWrist].untouchable        = (void*) 1;
    stp[JamesSkeleton_LowerRightElbow].untouchable   = (void*) 1;
    stp[JamesSkeleton_LowerLeftElbow].untouchable    = (void*) 1;
    stp[JamesSkeleton_UpperRightElbow].untouchable   = (void*) 1;
    stp[JamesSkeleton_UpperLeftElbow].untouchable    = (void*) 1;
    stp[JamesSkeleton_RightFoot].untouchable         = (void*) 1;
    stp[JamesSkeleton_LeftFoot].untouchable          = (void*) 1;
    stp[JamesSkeleton_RightShoulder].untouchable     = (void*) 1;
    stp[JamesSkeleton_LeftShoulder].untouchable      = (void*) 1;
    stp[JamesSkeleton_RightAnkle].untouchable        = (void*) 1;
    stp[JamesSkeleton_LeftAnkle].untouchable         = (void*) 1;
    stp[JamesSkeleton_RightBottomJacket].untouchable = (void*) 1;
    stp[JamesSkeleton_LeftBottomJacket].untouchable  = (void*) 1;
    stp[JamesSkeleton_RightEye].untouchable          = (void*) 1;
    stp[JamesSkeleton_Jaw].untouchable               = (void*) 1;
    stp[JamesSkeleton_LeftEye].untouchable           = (void*) 1;
    stp[JamesSkeleton_RightShoulderTop].untouchable  = (void*) 1;
    stp[JamesSkeleton_LeftShoulderTop].untouchable   = (void*) 1;
    stp[JamesSkeleton_CenterRightJacket].untouchable = (void*) 1;
    stp[JamesSkeleton_CenterLeftJacket].untouchable  = (void*) 1;
    stp[JamesSkeleton_Head].untouchable              = (void*) 1;
    stp[JamesSkeleton_LowerRightKnee].untouchable    = (void*) 1;
    stp[JamesSkeleton_LowerLeftKnee].untouchable     = (void*) 1;
    stp[JamesSkeleton_UpperRightJacket].untouchable  = (void*) 1;
    stp[JamesSkeleton_UpperLeftJacket].untouchable   = (void*) 1;
    stp[JamesSkeleton_RightCollar].untouchable       = (void*) 1;
    stp[JamesSkeleton_LeftCollar].untouchable        = (void*) 1;
    stp[JamesSkeleton_Neck].untouchable              = (void*) 1;
    stp[JamesSkeleton_RightHip].untouchable          = (void*) 1;
    stp[JamesSkeleton_LeftHip].untouchable           = (void*) 1;
    stp[JamesSkeleton_Chest].untouchable             = (void*) 1;
    stp[JamesSkeleton_Torso].untouchable             = (void*) 1;
    stp[JamesSkeleton_LowerRoot].untouchable         = (void*) 1;
    stp[JamesSkeleton_UpperRoot].untouchable         = (void*) 1;
}

void mizResetUntouchWithoutKnee(shSkelton* stp) {
    stp[JamesSkeleton_LeftHand].untouchable          = (void*) 0;
    stp[JamesSkeleton_RightSleeve].untouchable       = (void*) 0;
    stp[JamesSkeleton_RightCuff].untouchable         = (void*) 0;
    stp[JamesSkeleton_LeftCuff].untouchable          = (void*) 0;
    stp[JamesSkeleton_LeftWrist].untouchable         = (void*) 0;
    stp[JamesSkeleton_RightWrist].untouchable        = (void*) 0;
    stp[JamesSkeleton_LowerRightElbow].untouchable   = (void*) 0;
    stp[JamesSkeleton_LowerLeftElbow].untouchable    = (void*) 0;
    stp[JamesSkeleton_UpperRightElbow].untouchable   = (void*) 0;
    stp[JamesSkeleton_UpperLeftElbow].untouchable    = (void*) 0;
    stp[JamesSkeleton_RightFoot].untouchable         = (void*) 0;
    stp[JamesSkeleton_LeftFoot].untouchable          = (void*) 0;
    stp[JamesSkeleton_RightShoulder].untouchable     = (void*) 0;
    stp[JamesSkeleton_LeftShoulder].untouchable      = (void*) 0;
    stp[JamesSkeleton_RightAnkle].untouchable        = (void*) 0;
    stp[JamesSkeleton_LeftAnkle].untouchable         = (void*) 0;
    stp[JamesSkeleton_RightBottomJacket].untouchable = (void*) 0;
    stp[JamesSkeleton_LeftBottomJacket].untouchable  = (void*) 0;
    stp[JamesSkeleton_RightEye].untouchable          = (void*) 0;
    stp[JamesSkeleton_Jaw].untouchable               = (void*) 0;
    stp[JamesSkeleton_LeftEye].untouchable           = (void*) 0;
    stp[JamesSkeleton_RightShoulderTop].untouchable  = (void*) 0;
    stp[JamesSkeleton_LeftShoulderTop].untouchable   = (void*) 0;
    stp[JamesSkeleton_CenterRightJacket].untouchable = (void*) 0;
    stp[JamesSkeleton_CenterLeftJacket].untouchable  = (void*) 0;
    stp[JamesSkeleton_Head].untouchable              = (void*) 0;
    stp[JamesSkeleton_LowerRightKnee].untouchable    = (void*) 0;
    stp[JamesSkeleton_LowerLeftKnee].untouchable     = (void*) 0;
    stp[JamesSkeleton_UpperRightJacket].untouchable  = (void*) 0;
    stp[JamesSkeleton_UpperLeftJacket].untouchable   = (void*) 0;
    stp[JamesSkeleton_RightCollar].untouchable       = (void*) 0;
    stp[JamesSkeleton_LeftCollar].untouchable        = (void*) 0;
    stp[JamesSkeleton_Neck].untouchable              = (void*) 0;
    stp[JamesSkeleton_RightHip].untouchable          = (void*) 0;
    stp[JamesSkeleton_LeftHip].untouchable           = (void*) 0;
    stp[JamesSkeleton_Chest].untouchable             = (void*) 0;
    stp[JamesSkeleton_Torso].untouchable             = (void*) 0;
    stp[JamesSkeleton_LowerRoot].untouchable         = (void*) 0;
    stp[JamesSkeleton_UpperRoot].untouchable         = (void*) 0;
}

void MariaSetUntouchWithoutNeck(shSkelton* stp) {
    int i; // r5

    for (i = 0; stp->next != NULL; stp = stp->next, i++)
        if (i != MariaSkeleton_Neck && i != MariaSkeleton_Head)
            stp->untouchable = (void*) 1;
}

void MariaResetUntouchWithoutNeck(shSkelton* stp) {
    int i; // r5

    for (i = 0; stp->next != NULL; stp = stp->next, i++)
        if (i != MariaSkeleton_Neck && i != MariaSkeleton_Head)
            stp->untouchable = (void*) 0;
}
