package com.defold.crashlytics;

import android.app.Activity;

import android.util.Log;
import com.google.firebase.crashlytics.FirebaseCrashlytics;

public class CrashlyticsJNI {
    private static final String TAG = "CashlyticsJNI";
    public static native void firebaseAddToQueue(int msg, String json);

    private FirebaseCrashlytics crashlytics;
    private Activity activity;

    private static final int MSG_ERROR              = 0;
    private static final int MSG_INSTANCE_ID        = 1;

    public CrashlyticsJNI(Activity activity) {
        this.activity = activity;
    }

    public void initialize(){
        this.crashlytics = FirebaseCrashlytics.getInstance();
        this.crashlytics.setCrashlyticsCollectionEnabled(true);
        this.crashlytics.sendUnsentReports();
    }

    public void setUserId(String userId){
        this.crashlytics.setUserId(userId);
    }

    public void recordException(String message){
        this.crashlytics.recordException(new Exception(message));
    }

    public void log(String message) {
        this.crashlytics.log(message);
    }

}