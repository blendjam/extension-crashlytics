#if defined(DM_PLATFORM_ANDROID)

#include <dmsdk/dlib/android.h>
#include "extension.h"
#include "com_defold_crashlytics_CrashlyticsJNI.h"

struct CrashlyticsJNI
{
	jobject m_JNI;

	jmethodID m_Init;
	jmethodID m_RecordException;
	jmethodID m_SetUserId;
	jmethodID m_Log;
};

static CrashlyticsJNI g_crashlytics;

static void CallVoidMethod(jobject instance, jmethodID method)
{
	dmAndroid::ThreadAttacher threadAttacher;
	JNIEnv* env = threadAttacher.GetEnv();
	env->CallVoidMethod(instance, method);
}

static void CallStringMethod(jobject instance, jmethodID method, const char* str)
{
	dmAndroid::ThreadAttacher threadAttacher;
	JNIEnv* env = threadAttacher.GetEnv();
	jstring jstr = env->NewStringUTF(str);
	env->CallVoidMethod(instance, method, jstr);
	env->DeleteLocalRef(jstr);
}

static void InitJNIMethods(JNIEnv* env, jclass cls)
{
	g_crashlytics.m_Init = env->GetMethodID(cls, "initialize", "()V");
	g_crashlytics.m_RecordException = env->GetMethodID(cls, "recordException", "(Ljava/lang/String;)V");
	g_crashlytics.m_SetUserId = env->GetMethodID(cls, "setUserId", "(Ljava/lang/String;)V");
	g_crashlytics.m_Log = env->GetMethodID(cls, "log", "(Ljava/lang/String;)V");
}

int EXTENSION_INIT(lua_State *L) {
	CallVoidMethod(g_crashlytics.m_JNI, g_crashlytics.m_Init);
	return 0;
}

int EXTENSION_RECORD_EXCEPTION(lua_State *L) {
	const char * message = luaL_checkstring(L, 1);
	CallStringMethod(g_crashlytics.m_JNI, g_crashlytics.m_RecordException, message);
	return 0;
}

int EXTENSION_SET_USER_ID(lua_State *L) {
	const char* user_id = luaL_checkstring(L, 1);
	CallStringMethod(g_crashlytics.m_JNI, g_crashlytics.m_SetUserId, user_id);
	return 0;
}

int EXTENSION_LOG(lua_State *L) {
	const char* message = luaL_checkstring(L, 1);
	CallStringMethod(g_crashlytics.m_JNI, g_crashlytics.m_Log, message);
	return 0;
}

void EXTENSION_INITIALIZE(lua_State *L) {
	dmAndroid::ThreadAttacher threadAttacher;
	JNIEnv* env = threadAttacher.GetEnv();
	jclass cls = dmAndroid::LoadClass(env, "com.defold.crashlytics.CrashlyticsJNI");

	InitJNIMethods(env, cls);

	jmethodID jni_constructor = env->GetMethodID(cls, "<init>", "(Landroid/app/Activity;)V");
	g_crashlytics.m_JNI = env->NewGlobalRef(env->NewObject(cls, jni_constructor, threadAttacher.GetActivity()->clazz));
	dmLogInfo("Crashlytics extension initialized");
}

void EXTENSION_UPDATE(lua_State *L) {
}

void EXTENSION_APP_ACTIVATE(lua_State *L) {
}

void EXTENSION_APP_DEACTIVATE(lua_State *L) {
}

void EXTENSION_FINALIZE(lua_State *L) {
}

#endif //DM_PLATFORM_ANDROID
