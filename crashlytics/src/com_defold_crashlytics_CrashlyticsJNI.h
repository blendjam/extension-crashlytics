#if defined(DM_PLATFORM_ANDROID)

#include <jni.h>
/* Header for class com_defold_crashlytics_CrashlyticsJNI */

#ifndef COM_DEFOLD_CRASHLYTICS_CRASHLYTICSJNI_H
#define COM_DEFOLD_CRASHLYTICS_CRASHLYTICSJNI_H
#ifdef __cplusplus
extern "C" {
#endif
  /*
  * Class:    com_defold_crashlytics_CrashlyticsJNI 
  * Method:    firebaseAddToQueue_first_arg
  * Signature: (ILjava/lang/String;I)V
  */

  JNIEXPORT void JNICALL Java_com_defold_crashlytics_CrashlyticsJNI_firebaseAddToQueue
  (JNIEnv*, jclass, jint, jstring);

#ifdef __cplusplus
}
#endif
#endif

#endif
