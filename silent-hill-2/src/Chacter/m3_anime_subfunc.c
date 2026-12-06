#include "Chacter/character.h"
#include "Chacter/james_skeleton.h"
#include "Chacter/maria_skeleton.h"

#line 37
void sh_PJMS_SetUntouchUpper(shSkelton* stp) {
    stp[JamesSkeleton_UpperRoot].untouchable        =
    stp[JamesSkeleton_Torso].untouchable            = 
    stp[JamesSkeleton_Chest].untouchable            = 
    stp[JamesSkeleton_Neck].untouchable             = 
    stp[JamesSkeleton_LeftCollar].untouchable       = 
    stp[JamesSkeleton_RightCollar].untouchable      = 
    stp[JamesSkeleton_UpperLeftJacket].untouchable  = 
    stp[JamesSkeleton_UpperRightJacket].untouchable = 
    stp[JamesSkeleton_Head].untouchable             = 
    stp[JamesSkeleton_LeftShoulderTop].untouchable  = 
    stp[JamesSkeleton_RightShoulderTop].untouchable = 
    stp[JamesSkeleton_LeftEye].untouchable          = 
    stp[JamesSkeleton_Jaw].untouchable              = 
    stp[JamesSkeleton_RightEye].untouchable         = 

    stp[JamesSkeleton_LeftShoulder].untouchable     = 
    stp[JamesSkeleton_RightShoulder].untouchable    = 
    stp[JamesSkeleton_UpperLeftElbow].untouchable   = 
    stp[JamesSkeleton_UpperRightElbow].untouchable  = 
    stp[JamesSkeleton_LowerLeftElbow].untouchable   = 
    stp[JamesSkeleton_LowerRightElbow].untouchable  = 
    stp[JamesSkeleton_RightWrist].untouchable       = 
    stp[JamesSkeleton_LeftWrist].untouchable        = 
    stp[JamesSkeleton_LeftCuff].untouchable         = 
    stp[JamesSkeleton_RightCuff].untouchable        = 
    stp[JamesSkeleton_RightSleeve].untouchable      = 
    stp[JamesSkeleton_LeftHand].untouchable         = (void*) 1;
}
#line 105
void sh_PJMS_SetUntouchUnder(shSkelton* stp) {
    stp[JamesSkeleton_LowerRoot].untouchable         = 
    stp[JamesSkeleton_LeftHip].untouchable           = 
    stp[JamesSkeleton_RightHip].untouchable          = 
    stp[JamesSkeleton_UpperLeftKnee].untouchable     = 
    stp[JamesSkeleton_UpperRightKnee].untouchable    = 
    stp[JamesSkeleton_LowerLeftKnee].untouchable     = 
    stp[JamesSkeleton_LowerRightKnee].untouchable    = 
    stp[JamesSkeleton_CenterLeftJacket].untouchable  = 
    stp[JamesSkeleton_CenterRightJacket].untouchable = 
    stp[JamesSkeleton_LeftBottomJacket].untouchable  = 
    stp[JamesSkeleton_RightBottomJacket].untouchable = 
    stp[JamesSkeleton_LeftAnkle].untouchable         = 
    stp[JamesSkeleton_RightAnkle].untouchable        = 
    stp[JamesSkeleton_LeftFoot].untouchable          = 
    stp[JamesSkeleton_RightFoot].untouchable         = (void*) 1;
}

#line 155
void sh_PJMS_ResetUntouchUpper(shSkelton* stp) {
    stp[JamesSkeleton_UpperRoot].untouchable        = 
    stp[JamesSkeleton_Torso].untouchable            = 
    stp[JamesSkeleton_Chest].untouchable            = 
    stp[JamesSkeleton_Neck].untouchable             = 
    stp[JamesSkeleton_LeftCollar].untouchable       = 
    stp[JamesSkeleton_RightCollar].untouchable      = 
    stp[JamesSkeleton_UpperLeftJacket].untouchable  = 
    stp[JamesSkeleton_UpperRightJacket].untouchable = 
    stp[JamesSkeleton_Head].untouchable             = 
    stp[JamesSkeleton_LeftShoulderTop].untouchable  = 
    stp[JamesSkeleton_RightShoulderTop].untouchable = 
    stp[JamesSkeleton_LeftEye].untouchable          = 
    stp[JamesSkeleton_Jaw].untouchable              = 
    stp[JamesSkeleton_RightEye].untouchable         = 

    stp[JamesSkeleton_LeftShoulder].untouchable     = 
    stp[JamesSkeleton_RightShoulder].untouchable    = 
    stp[JamesSkeleton_UpperLeftElbow].untouchable   = 
    stp[JamesSkeleton_UpperRightElbow].untouchable  = 
    stp[JamesSkeleton_LowerLeftElbow].untouchable   = 
    stp[JamesSkeleton_LowerRightElbow].untouchable  = 
    stp[JamesSkeleton_RightWrist].untouchable       = 
    stp[JamesSkeleton_LeftWrist].untouchable        = 
    stp[JamesSkeleton_LeftCuff].untouchable         = 
    stp[JamesSkeleton_RightCuff].untouchable        = 
    stp[JamesSkeleton_RightSleeve].untouchable      = 
    stp[JamesSkeleton_LeftHand].untouchable         = (void*) 0;
}

#line 218
void sh_PJMS_ResetUntouchUnder(shSkelton* stp) {
    stp[JamesSkeleton_LowerRoot].untouchable         = 
    stp[JamesSkeleton_LeftHip].untouchable           = 
    stp[JamesSkeleton_RightHip].untouchable          = 
    stp[JamesSkeleton_UpperLeftKnee].untouchable     = 
    stp[JamesSkeleton_UpperRightKnee].untouchable    = 
    stp[JamesSkeleton_LowerLeftKnee].untouchable     = 
    stp[JamesSkeleton_LowerRightKnee].untouchable    = 
    stp[JamesSkeleton_CenterLeftJacket].untouchable  = 
    stp[JamesSkeleton_CenterRightJacket].untouchable = 
    stp[JamesSkeleton_LeftBottomJacket].untouchable  = 
    stp[JamesSkeleton_RightBottomJacket].untouchable = 
    stp[JamesSkeleton_LeftAnkle].untouchable         = 
    stp[JamesSkeleton_RightAnkle].untouchable        = 
    stp[JamesSkeleton_LeftFoot].untouchable          = 
    stp[JamesSkeleton_RightFoot].untouchable         = (void*) 0;
}

#line 384
void mizSetUntouchWithoutKnee(shSkelton* stp) {
    stp[JamesSkeleton_UpperRoot].untouchable         =
    stp[JamesSkeleton_LowerRoot].untouchable         = 

    stp[JamesSkeleton_Torso].untouchable             = 
    stp[JamesSkeleton_Chest].untouchable             = 
    stp[JamesSkeleton_LeftHip].untouchable           = 
    stp[JamesSkeleton_RightHip].untouchable          = 

    stp[JamesSkeleton_Neck].untouchable              = 
    stp[JamesSkeleton_LeftCollar].untouchable        = 
    stp[JamesSkeleton_RightCollar].untouchable       = 
    stp[JamesSkeleton_UpperLeftJacket].untouchable   = 
    stp[JamesSkeleton_UpperRightJacket].untouchable  = 
    stp[JamesSkeleton_LowerLeftKnee].untouchable     = 
    stp[JamesSkeleton_LowerRightKnee].untouchable    = 

    stp[JamesSkeleton_Head].untouchable              = 
    stp[JamesSkeleton_CenterLeftJacket].untouchable  = 
    stp[JamesSkeleton_CenterRightJacket].untouchable = 
    stp[JamesSkeleton_LeftShoulderTop].untouchable   = 
    stp[JamesSkeleton_RightShoulderTop].untouchable  = 

    stp[JamesSkeleton_LeftEye].untouchable           = 
    stp[JamesSkeleton_Jaw].untouchable               = 
    stp[JamesSkeleton_RightEye].untouchable          = 

    stp[JamesSkeleton_LeftBottomJacket].untouchable  = 
    stp[JamesSkeleton_RightBottomJacket].untouchable = 
    stp[JamesSkeleton_LeftAnkle].untouchable         = 
    stp[JamesSkeleton_RightAnkle].untouchable        = 
    stp[JamesSkeleton_LeftShoulder].untouchable      = 
    stp[JamesSkeleton_RightShoulder].untouchable     = 
    stp[JamesSkeleton_LeftFoot].untouchable          = 
    stp[JamesSkeleton_RightFoot].untouchable         = 

    stp[JamesSkeleton_UpperLeftElbow].untouchable    = 
    stp[JamesSkeleton_UpperRightElbow].untouchable   = 
    stp[JamesSkeleton_LowerLeftElbow].untouchable    = 
    stp[JamesSkeleton_LowerRightElbow].untouchable   = 
    stp[JamesSkeleton_RightWrist].untouchable        = 
    stp[JamesSkeleton_LeftWrist].untouchable         = 
    stp[JamesSkeleton_LeftCuff].untouchable          = 
    stp[JamesSkeleton_RightCuff].untouchable         = 
    stp[JamesSkeleton_RightSleeve].untouchable       = 
    stp[JamesSkeleton_LeftHand].untouchable          =  (void*) 1;
}

#line 433
void mizResetUntouchWithoutKnee(shSkelton* stp) {
    stp[JamesSkeleton_UpperRoot].untouchable         =
    stp[JamesSkeleton_LowerRoot].untouchable         = 
    
    stp[JamesSkeleton_Torso].untouchable             = 
    stp[JamesSkeleton_Chest].untouchable             = 
    stp[JamesSkeleton_LeftHip].untouchable           = 
    stp[JamesSkeleton_RightHip].untouchable          = 
        
    stp[JamesSkeleton_Neck].untouchable              = 
    stp[JamesSkeleton_LeftCollar].untouchable        = 
    stp[JamesSkeleton_RightCollar].untouchable       = 
    stp[JamesSkeleton_UpperLeftJacket].untouchable   = 
    stp[JamesSkeleton_UpperRightJacket].untouchable  = 
    stp[JamesSkeleton_LowerLeftKnee].untouchable     = 
    stp[JamesSkeleton_LowerRightKnee].untouchable    = 
        
    stp[JamesSkeleton_Head].untouchable              = 
    stp[JamesSkeleton_CenterLeftJacket].untouchable  = 
    stp[JamesSkeleton_CenterRightJacket].untouchable = 
    stp[JamesSkeleton_LeftShoulderTop].untouchable   = 
    stp[JamesSkeleton_RightShoulderTop].untouchable  = 
    stp[JamesSkeleton_LeftEye].untouchable           = 
    stp[JamesSkeleton_Jaw].untouchable               = 
    stp[JamesSkeleton_RightEye].untouchable          = 
        
    stp[JamesSkeleton_LeftBottomJacket].untouchable  = 
    stp[JamesSkeleton_RightBottomJacket].untouchable = 
    stp[JamesSkeleton_LeftAnkle].untouchable         = 
    stp[JamesSkeleton_RightAnkle].untouchable        = 
    stp[JamesSkeleton_LeftShoulder].untouchable      = 
    stp[JamesSkeleton_RightShoulder].untouchable     = 
    stp[JamesSkeleton_LeftFoot].untouchable          = 
    stp[JamesSkeleton_RightFoot].untouchable         = 
    stp[JamesSkeleton_UpperLeftElbow].untouchable    = 
    stp[JamesSkeleton_UpperRightElbow].untouchable   = 
    stp[JamesSkeleton_LowerLeftElbow].untouchable    = 
    stp[JamesSkeleton_LowerRightElbow].untouchable   = 
    stp[JamesSkeleton_RightWrist].untouchable        = 
    stp[JamesSkeleton_LeftWrist].untouchable         = 
    stp[JamesSkeleton_LeftCuff].untouchable          = 
    stp[JamesSkeleton_RightCuff].untouchable         = 
    stp[JamesSkeleton_RightSleeve].untouchable       = 
    stp[JamesSkeleton_LeftHand].untouchable          =  (void*) 0;
}

#line 583
void MariaSetUntouchWithoutNeck(shSkelton* stp) {
    int i = 0; // r5
    for (; stp->next != NULL; stp = stp->next, i++)
        if (i != MariaSkeleton_Neck && i != MariaSkeleton_Head)
            stp->untouchable = (void*) 1;
}

#line 598
void MariaResetUntouchWithoutNeck(shSkelton* stp) {
    int i = 0; // r5

    for (; stp->next != NULL; stp = stp->next, i++)
        if (i != MariaSkeleton_Neck && i != MariaSkeleton_Head)
            stp->untouchable = (void*) 0;
}
