package org.libsdl.app;

import java.io.IOException;
import java.io.InputStream;
import java.util.Arrays;
import java.lang.reflect.Method;
import java.util.Objects;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;

import android.app.*;
import android.content.*;
import android.content.res.Resources;
import android.text.InputType;
import android.text.Editable;
import android.text.Selection;
import android.view.*;
import android.view.inputmethod.BaseInputConnection;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputConnection;
import android.view.inputmethod.InputMethodManager;
import android.widget.RelativeLayout;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.Space;
import android.widget.TextView;
import android.os.*;
import android.util.Log;
import android.util.SparseArray;
import android.graphics.*;
import android.graphics.drawable.Drawable;
import android.hardware.*;
import android.content.pm.ActivityInfo;

import androidx.appcompat.app.AppCompatActivity;

// CRAWL HACK: Custom keyboard
import org.develz.crawl.DCSSKeyboard;
import org.develz.crawl.DCSSKeyboardExtra;
import org.develz.crawl.R;


/**
    SDL Activity
*/
public class SDLActivity extends AppCompatActivity {

    private static final String TAG = "SDL";

    public static boolean mIsResumedCalled, mIsSurfaceReady, mHasFocus;

    // Handle the state of the native layer
    public enum NativeState {
           INIT, RESUMED, PAUSED
    }

    public static NativeState mNextNativeState;
    public static NativeState mCurrentNativeState;

    public static boolean mExitCalledFromJava;

    /** If shared libraries (e.g. SDL or the native application) could not be loaded. */
    public static boolean mBrokenLibraries;

    // If we want to separate mouse and touch events.
    //  This is only toggled in native code when a hint is set!
    public static boolean mSeparateMouseAndTouch;

    // Main components
    protected static SDLActivity mSingleton;
    protected static SDLSurface mSurface;
    protected static DCSSKeyboard mKeyboard;
    private static Button mRestoreWings;
    protected static DCSSKeyboardExtra mKeyboardExtra;
    protected static int keyboardOption;
    protected static int extraKeyboardOption;
    protected static int keyboardSize;
    protected static boolean fullScreen;
    protected static View mTextEdit;
    protected static boolean mScreenKeyboardShown;
    private static int mInputContext = -1;
    private static boolean mTemporaryIme;
    private static boolean mTemporaryImeSeen;
    private static boolean mImeBackPending;
    private static int mImeUnobscuredHeight;
    protected static ViewGroup mLayout;
    protected static LinearLayout keyboardsLayout;
    protected static SDLClipboardHandler mClipboardHandler;

    // Phase 2: Window insets tracking (status bar, nav bar, IME)
    protected static int mSystemTopInset;
    protected static int mSystemBottomInset;
    protected static int mImeBottomInset;

    // This is what SDL runs in. It invokes SDL_main(), eventually
    protected static Thread mSDLThread;

    /**
     * This method returns the name of the shared object with the application entry point
     * It can be overridden by derived classes.
     */
    protected String getMainSharedObject() {
        String library;
        String[] libraries = SDLActivity.mSingleton.getLibraries();
        if (libraries.length > 0) {
            library = "lib" + libraries[libraries.length - 1] + ".so";
        } else {
            library = "libmain.so";
        }
        return library;
    }

    /**
     * This method returns the name of the application entry point
     * It can be overridden by derived classes.
     */
    protected String getMainFunction() {
        return "SDL_main";
    }

    /**
     * This method is called by SDL before loading the native shared libraries.
     * It can be overridden to provide names of shared libraries to be loaded.
     * The default implementation returns the defaults. It never returns null.
     * An array returned by a new implementation must at least contain "SDL2".
     * Also keep in mind that the order the libraries are loaded may matter.
     * @return names of shared libraries to be loaded (e.g. "SDL2", "main").
     */
    protected String[] getLibraries() {
        return new String[] {
            "SDL2",
            // "SDL2_image",
            // "SDL2_mixer",
            // "SDL2_net",
            // "SDL2_ttf",
            "main"
        };
    }

    // Load the .so
    public void loadLibraries() {
       for (String lib : getLibraries()) {
          System.loadLibrary(lib);
       }
    }

    /**
     * This method is called by SDL before starting the native application thread.
     * It can be overridden to provide the arguments after the application name.
     * The default implementation returns an empty array. It never returns null.
     * @return arguments for the native application.
     */
    protected String[] getArguments() {
        return new String[0];
    }

    public static void initialize() {
        // The static nature of the singleton and Android quirkyness force us to initialize everything here
        // Otherwise, when exiting the app and returning to it, these variables *keep* their pre exit values
        mSingleton = null;
        mSurface = null;
        mKeyboard = null;
        mRestoreWings = null;
        mKeyboardExtra = null;
        keyboardOption = 0;
        extraKeyboardOption = 0;
        keyboardSize = 0;
        fullScreen = true;
        mTextEdit = null;
        mInputContext = -1;
        mTemporaryIme = false;
        mTemporaryImeSeen = false;
        mImeBackPending = false;
        mImeUnobscuredHeight = 0;
        mLayout = null;
        keyboardsLayout = null;
        mClipboardHandler = null;
        mSDLThread = null;
        mExitCalledFromJava = false;
        mBrokenLibraries = false;
        mIsResumedCalled = false;
        mIsSurfaceReady = false;
        mHasFocus = true;
        mNextNativeState = NativeState.INIT;
        mCurrentNativeState = NativeState.INIT;
        // CRAWL HACK: Custom keyboard
        mScreenKeyboardShown = false;
        // Phase 2: Window insets
        mSystemTopInset = 0;
        mSystemBottomInset = 0;
        mImeBottomInset = 0;
    }

    // Setup
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        Log.v(TAG, "Device: " + android.os.Build.DEVICE);
        Log.v(TAG, "Model: " + android.os.Build.MODEL);
        Log.v(TAG, "onCreate()");
        super.onCreate(savedInstanceState);

        // Load shared libraries
        String errorMsgBrokenLib = "";
        try {
            loadLibraries();
        } catch(UnsatisfiedLinkError e) {
            System.err.println(e.getMessage());
            mBrokenLibraries = true;
            errorMsgBrokenLib = e.getMessage();
        } catch(Exception e) {
            System.err.println(e.getMessage());
            mBrokenLibraries = true;
            errorMsgBrokenLib = e.getMessage();
        }

        if (mBrokenLibraries)
        {
            AlertDialog.Builder dlgAlert  = new AlertDialog.Builder(this);
            dlgAlert.setMessage(getString(R.string.sdl_startup_error)
                  + System.getProperty("line.separator")
                  + System.getProperty("line.separator")
                  + getString(R.string.sdl_error_detail, errorMsgBrokenLib));
            dlgAlert.setTitle(R.string.sdl_error_title);
            dlgAlert.setPositiveButton(R.string.sdl_exit,
                new DialogInterface.OnClickListener() {
                    @Override
                    public void onClick(DialogInterface dialog,int id) {
                        // if this button is clicked, close current activity
                        SDLActivity.mSingleton.finish();
                    }
                });
           dlgAlert.setCancelable(false);
           dlgAlert.create().show();

           return;
        }

        // Set up JNI
        SDL.setupJNI();

        // Initialize state
        SDL.initialize();

        // So we can call stuff from static callbacks
        mSingleton = this;
        SDL.setContext(this);

        if (Build.VERSION.SDK_INT >= 11) {
            mClipboardHandler = new SDLClipboardHandler_API11();
        } else {
            /* Before API 11, no clipboard notification (eg no SDL_CLIPBOARDUPDATE) */
            mClipboardHandler = new SDLClipboardHandler_Old();
        }

        // CRAWL HACK: Custom keyboard (START)
        Intent intent = getIntent();
        long activityTime = SystemClock.elapsedRealtime();
        long clickTime = intent.getLongExtra("startup_click_ms", activityTime);
        Log.i("AndroidStartup", "sdl_activity_on_create elapsed_realtime_ms="
                + activityTime + " since_click_ms=" + (activityTime - clickTime));
        keyboardOption = intent.getIntExtra("keyboard", 0);
        Log.i(TAG, "Keyboard option: " + keyboardOption);
        extraKeyboardOption = intent.getIntExtra("extra_keyboard", 0);
        Log.i(TAG, "Extra keyboard option: " + extraKeyboardOption);
        keyboardSize = intent.getIntExtra("keyboard_size", 0);
        Log.i(TAG, "Extra keyboard option: " + keyboardSize);
        fullScreen = intent.getBooleanExtra("full_screen", false);
        Log.i(TAG, "Full screen: " + fullScreen);

        mLayout = new RelativeLayout(this);
        mLayout.setFitsSystemWindows(true);
        // Phase 2: capture system bar insets + IME (keyboard) insets via the modern API.
        // The listener replicates fitsSystemWindows padding behavior while giving us
        // explicit access to inset values for Surface sizing and future portrait layout.
        if (Build.VERSION.SDK_INT >= 21) {
            mLayout.setOnApplyWindowInsetsListener((v, insets) -> {
                int bottomInset = insets.getSystemWindowInsetBottom();
                if (Build.VERSION.SDK_INT >= 30)
                    bottomInset = insets.getInsets(WindowInsets.Type.systemBars()).bottom;
                int leftInset = insets.getSystemWindowInsetLeft();
                int topInset = insets.getSystemWindowInsetTop();
                int rightInset = insets.getSystemWindowInsetRight();
                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P
                        && insets.getDisplayCutout() != null) {
                    DisplayCutout cutout = insets.getDisplayCutout();
                    bottomInset = safeInset(bottomInset, cutout.getSafeInsetBottom(), false);
                    leftInset = safeInset(leftInset, cutout.getSafeInsetLeft(), false);
                    topInset = safeInset(topInset, cutout.getSafeInsetTop(), fullScreen);
                    rightInset = safeInset(rightInset, cutout.getSafeInsetRight(), false);
                } else if (fullScreen) {
                    topInset = 0;
                }
                mSystemTopInset = topInset;
                mSystemBottomInset = bottomInset;
                if (Build.VERSION.SDK_INT >= 30) {
                    mImeBottomInset = insets.getInsets(WindowInsets.Type.ime()).bottom;
                    if (mTemporaryIme) {
                        // Floating keyboards can be visible with a zero
                        // bottom inset; their dismissal must also restore us.
                        if (insets.isVisible(WindowInsets.Type.ime())) mTemporaryImeSeen = true;
                        else if (mTemporaryImeSeen) finishTemporaryIme();
                    }
                } else {
                    mImeBottomInset = 0;
                }
                if (leftInset != v.getPaddingLeft() || rightInset != v.getPaddingRight()
                        || topInset != v.getPaddingTop() || bottomInset != v.getPaddingBottom())
                    cancelLayoutTouches();
                v.setPadding(leftInset, topInset, rightInset, bottomInset);
                updateSurfaceSize();
                return insets.consumeSystemWindowInsets();
            });
        }
        mLayout.setBackgroundColor(getResources().getColor(R.color.black));
        mSurface = new SDLSurface(getApplication());
        mKeyboard = new DCSSKeyboard(this);
        mKeyboard.setVisibility(View.INVISIBLE);
        mKeyboard.initKeyboard(keyboardOption, keyboardSize);
        mKeyboard.setSystemKeyboardAction(SDLActivity::showTemporarySystemKeyboard);
        mKeyboard.setGeometryListener(() -> {
            if (mSingleton == this) {
                mSurface.cancelTouch();
                updateSurfaceSize();
            }
        });
        mKeyboardExtra = new DCSSKeyboardExtra(this);
        mKeyboardExtra.setVisibility(View.INVISIBLE);
        mKeyboardExtra.initKeyboard(extraKeyboardOption, keyboardSize);

        // Add the SDLSurface to the main layout aligned top
        RelativeLayout.LayoutParams sdlLParams = new RelativeLayout.LayoutParams(
                RelativeLayout.LayoutParams.MATCH_PARENT, RelativeLayout.LayoutParams.MATCH_PARENT);
        sdlLParams.addRule(RelativeLayout.ALIGN_PARENT_TOP);
        mSurface.setLayoutParams(sdlLParams);
        mLayout.addView(mSurface);

        // Main keyboard at the bottom and extra keyboard at the top
        keyboardsLayout = new LinearLayout(this);
        keyboardsLayout.setOrientation(LinearLayout.VERTICAL);
        LinearLayout.LayoutParams extraKeyLParams = new LinearLayout.LayoutParams(
                RelativeLayout.LayoutParams.MATCH_PARENT, RelativeLayout.LayoutParams.WRAP_CONTENT);
        if (extraKeyboardOption == 0 || extraKeyboardOption >= 3) {
            // Space between keyboards
            Space space = new Space(this);
            LinearLayout.LayoutParams spaceLParams = new LinearLayout.LayoutParams(
                    RelativeLayout.LayoutParams.MATCH_PARENT, RelativeLayout.LayoutParams.WRAP_CONTENT);
            spaceLParams.weight = 1;
            space.setLayoutParams(spaceLParams);
            keyboardsLayout.addView(space);
        } else {
            extraKeyLParams.weight = 1;
        }
        mKeyboardExtra.setLayoutParams(extraKeyLParams);
        keyboardsLayout.addView(mKeyboardExtra);
        if (keyboardOption == 1 || keyboardOption == 2 || keyboardOption == 4) {
            LinearLayout.LayoutParams mainKeyLParams = new LinearLayout.LayoutParams(
                    RelativeLayout.LayoutParams.MATCH_PARENT, RelativeLayout.LayoutParams.WRAP_CONTENT);
            mKeyboard.setLayoutParams(mainKeyLParams);
            keyboardsLayout.addView(mKeyboard);
        }

        // Add the keyboards to the main layout on top of the SDLSurface
        RelativeLayout.LayoutParams keyLParams = new RelativeLayout.LayoutParams(
                RelativeLayout.LayoutParams.MATCH_PARENT, RelativeLayout.LayoutParams.MATCH_PARENT);
        keyLParams.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);
        keyboardsLayout.setLayoutParams(keyLParams);
        mLayout.addView(keyboardsLayout);
        if (keyboardOption == 1 || keyboardOption == 2 || keyboardOption == 4) {
            // A single hit target inside the root's safe padding. All other
            // touches still reach SDL, including the centre of the dungeon.
            mRestoreWings = new Button(this);
            mRestoreWings.setText("\u2328\ufe0e");
            mRestoreWings.setTextSize(18);
            mRestoreWings.setPadding(0, 0, 0, 0);
            mRestoreWings.setBackgroundResource(R.drawable.kb_btn_magic);
            mRestoreWings.setTextColor(androidx.core.content.ContextCompat.getColor(
                    this, R.color.kb_magic_text));
            mRestoreWings.setAlpha(0.65f);
            mRestoreWings.setFocusable(false);
            mRestoreWings.setContentDescription(getString(R.string.keyboard_restore));
            mRestoreWings.setVisibility(View.GONE);
            mRestoreWings.setOnClickListener(v -> mKeyboard.restoreWings());
            int size = (int) Math.ceil(48 * getResources().getDisplayMetrics().density);
            RelativeLayout.LayoutParams corner = new RelativeLayout.LayoutParams(size, size);
            corner.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);
            corner.addRule(RelativeLayout.ALIGN_PARENT_LEFT);
            mLayout.addView(mRestoreWings, corner);
        }
        mLayout.addOnLayoutChangeListener((view, left, top, right, bottom,
                oldLeft, oldTop, oldRight, oldBottom) -> {
            if (mTemporaryIme && bottom - top != oldBottom - oldTop) {
                if (Build.VERSION.SDK_INT < 30) {
                    int threshold = Math.round(48 * getResources().getDisplayMetrics().density);
                    if (bottom - top < mImeUnobscuredHeight - threshold) {
                        mTemporaryImeSeen = true;
                    } else if (mTemporaryImeSeen) {
                        finishTemporaryIme();
                    }
                }
            }
            if (right - left != oldRight - oldLeft || bottom - top != oldBottom - oldTop) {
                cancelLayoutTouches();
            }
            updateSurfaceSize();
        });
        setContentView(mLayout);
        // The native deduplication cache survives an Activity recreation.
        // Request publication only after the replacement keyboard is ready.
        nativeResetInputContext();
        // CRAWL HACK: Custom keyboard (END)

        // Get filename from "Open with" of another application
        if (intent != null && intent.getData() != null) {
            String filename = intent.getData().getPath();
            if (filename != null) {
                Log.v(TAG, "Got filename: " + filename);
                SDLActivity.onNativeDropFile(filename);
            }
        }
    }

    protected static void cancelLayoutTouches() {
        if (mKeyboard != null) mKeyboard.cancelTouches();
        if (mSurface != null) mSurface.cancelTouch();
        if (mRestoreWings != null) {
            mRestoreWings.cancelPendingInputEvents();
            mRestoreWings.setPressed(false);
        }
    }

    // Events
    @Override
    protected void onPause() {
        cancelLayoutTouches();
        Log.v(TAG, "onPause()");

        // CRAWL HACK: the pause save is requested from handleNativeState(),
        // which every route into the background reaches.
        super.onPause();
        finishTemporaryIme();
        mNextNativeState = NativeState.PAUSED;
        mIsResumedCalled = false;

        if (SDLActivity.mBrokenLibraries) {
           return;
        }

        SDLActivity.handleNativeState();
    }

    @Override
    protected void onResume() {
        Log.v(TAG, "onResume()");
        super.onResume();
        mNextNativeState = NativeState.RESUMED;
        mIsResumedCalled = true;

        if (SDLActivity.mBrokenLibraries) {
           return;
        }

        SDLActivity.handleNativeState();
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        Log.v(TAG, "onWindowFocusChanged(): " + hasFocus);

        if (SDLActivity.mBrokenLibraries) {
           return;
        }

        // CRAWL HACK: Full screen
        // Once UI flags have been cleared (for example, by navigating away from the activity),
        // your app needs to reset them if you want to hide the bars again
        if (fullScreen) {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
                WindowInsetsController controller = getWindow().getInsetsController();
                if (controller != null) {
                    controller.hide(WindowInsets.Type.statusBars());
                }
            } else {
                View decorView = getWindow().getDecorView();
                int uiOptions = View.SYSTEM_UI_FLAG_FULLSCREEN;
                decorView.setSystemUiVisibility(uiOptions);
            }
        }

        SDLActivity.mHasFocus = hasFocus;
        if (hasFocus) {
           mNextNativeState = NativeState.RESUMED;
        } else {
           mNextNativeState = NativeState.PAUSED;
        }

        SDLActivity.handleNativeState();
    }

    @Override
    public void onLowMemory() {
        Log.v(TAG, "onLowMemory()");
        super.onLowMemory();

        if (SDLActivity.mBrokenLibraries) {
           return;
        }

        SDLActivity.nativeLowMemory();
    }

    @Override
    protected void onDestroy() {
        Log.v(TAG, "onDestroy()");

        if (SDLActivity.mBrokenLibraries) {
           super.onDestroy();
           // Reset everything in case the user re opens the app
           SDLActivity.initialize();
           return;
        }

        mNextNativeState = NativeState.PAUSED;
        SDLActivity.handleNativeState();

        // Send a quit message to the application
        SDLActivity.mExitCalledFromJava = true;
        SDLActivity.nativeQuit();

        // Now wait for the SDL thread to quit
        if (SDLActivity.mSDLThread != null) {
            try {
                SDLActivity.mSDLThread.join();
            } catch(Exception e) {
                Log.v(TAG, "Problem stopping thread: " + e);
            }
            SDLActivity.mSDLThread = null;

            //Log.v(TAG, "Finished waiting for SDL thread");
        }

        super.onDestroy();

        // Reset everything in case the user re opens the app
        SDLActivity.initialize();
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent event) {

        if (SDLActivity.mBrokenLibraries) {
           return false;
        }

        int keyCode = event.getKeyCode();
        if (consumeTemporaryImeBack(keyCode, event)) return true;

        // CRAWL HACK: Remap hardware keys
        // Use back key as escape
        if (keyCode == KeyEvent.KEYCODE_BACK) {
            if (event.getAction() == KeyEvent.ACTION_DOWN) {
                SDLActivity.onNativeKeyDown(KeyEvent.KEYCODE_ESCAPE);
            } else {
                SDLActivity.onNativeKeyUp(KeyEvent.KEYCODE_ESCAPE);
            }
            return true;
        }
        // Zoom out with volume down
        else if (keyCode == KeyEvent.KEYCODE_VOLUME_DOWN) {
            if (event.getAction() == KeyEvent.ACTION_DOWN) {
                SDLActivity.onNativeKeyDown(KeyEvent.KEYCODE_CTRL_LEFT);
                SDLActivity.onNativeKeyDown(KeyEvent.KEYCODE_MINUS);
            } else {
                SDLActivity.onNativeKeyUp(KeyEvent.KEYCODE_MINUS);
                SDLActivity.onNativeKeyUp(KeyEvent.KEYCODE_CTRL_LEFT);
            }
            return true;
        }
        // Zoom in with volume up
        else if (keyCode == KeyEvent.KEYCODE_VOLUME_UP) {
            if (event.getAction() == KeyEvent.ACTION_DOWN) {
                SDLActivity.onNativeKeyDown(KeyEvent.KEYCODE_CTRL_LEFT);
                SDLActivity.onNativeKeyDown(KeyEvent.KEYCODE_EQUALS);
            } else {
                SDLActivity.onNativeKeyUp(KeyEvent.KEYCODE_EQUALS);
                SDLActivity.onNativeKeyUp(KeyEvent.KEYCODE_CTRL_LEFT);
            }
            return true;
        }
        // TV devices send DPAD_CENTER instead of ENTER
        else if (keyCode == KeyEvent.KEYCODE_DPAD_CENTER) {
            if (event.getAction() == KeyEvent.ACTION_DOWN) {
                SDLActivity.onNativeKeyDown(KeyEvent.KEYCODE_ENTER);
            } else {
                SDLActivity.onNativeKeyUp(KeyEvent.KEYCODE_ENTER);
            }
        }

        // Ignore certain special keys so they're handled by Android
        if (keyCode == KeyEvent.KEYCODE_CAMERA ||
            keyCode == KeyEvent.KEYCODE_ZOOM_IN || /* API 11 */
            keyCode == KeyEvent.KEYCODE_ZOOM_OUT /* API 11 */
            ) {
            return false;
        }

        // CRAWL HACK: Process hardware keyboard events
        return mKeyboard.dispatchKeyEvent(event);
    }

    /* Transition to next state */
    public static void handleNativeState() {

        if (mNextNativeState == mCurrentNativeState) {
            // Already in same state, discard.
            return;
        }

        // Try a transition to init state
        if (mNextNativeState == NativeState.INIT) {

            mCurrentNativeState = mNextNativeState;
            return;
        }

        // Try a transition to paused state
        if (mNextNativeState == NativeState.PAUSED) {
            // CRAWL HACK: Save game. Every route into the background funnels
            // through this one RESUMED -> PAUSED transition: onPause(), losing
            // window focus to a system window such as the notification shade,
            // and surfaceDestroyed(). It is also the last moment SDLThread is
            // still running, because nativePause() below parks it in
            // Android_PumpEvents() until the next resume.
            //
            // The native call hands the save to SDLThread and waits for it
            // with a bound, so only ask when that thread can answer. Coming
            // from any state other than RESUMED means SDLThread is already
            // parked, and a departed thread (mSDLThread cleared by
            // handleNativeExit(), which then calls finish() and so reaches
            // this transition) would never answer at all; either way the wait
            // would just burn its whole timeout.
            if (mCurrentNativeState == NativeState.RESUMED
                    && mSDLThread != null) {
                nativeSaveGame();
            }
            nativePause();
            mSurface.handlePause();
            mCurrentNativeState = mNextNativeState;
            return;
        }

        // Try a transition to resumed state
        if (mNextNativeState == NativeState.RESUMED) {
            if (mIsSurfaceReady && mHasFocus && mIsResumedCalled) {
                if (mSDLThread == null) {
                    // This is the entry point to the C app.
                    // Start up the C app thread and enable sensor input for the first time
                    // FIXME: Why aren't we enabling sensor input at start?

                    final Thread sdlThread = new Thread(new SDLMain(), "SDLThread");
                    mSurface.enableSensor(Sensor.TYPE_ACCELEROMETER, true);
                    sdlThread.start();

                    // Set up a listener thread to catch when the native thread ends
                    mSDLThread = new Thread(new Runnable() {
                        @Override
                        public void run() {
                            try {
                                sdlThread.join();
                            } catch (Exception e) {
                                // Ignore any exception
                            } finally {
                                // Native thread has finished
                                if (!mExitCalledFromJava) {
                                    handleNativeExit();
                                }
                            }
                        }
                    }, "SDLThreadListener");

                    mSDLThread.start();
                }

                nativeResume();
                mSurface.handleResume();
                mCurrentNativeState = mNextNativeState;
            }
        }
    }

    /* The native thread has finished */
    public static void handleNativeExit() {
        SDLActivity.mSDLThread = null;
        mSingleton.finish();
    }


    // Messages from the SDLMain thread
    static final int COMMAND_CHANGE_TITLE = 1;
    static final int COMMAND_UNUSED = 2;
    static final int COMMAND_TEXTEDIT_HIDE = 3;
    static final int COMMAND_SET_KEEP_SCREEN_ON = 5;
    static final int COMMAND_UPDATE_KEYBOARD_VISIBILITY = 10;

    protected static final int COMMAND_USER = 0x8000;

    /**
     * This method is called by SDL if SDL did not handle a message itself.
     * This happens if a received message contains an unsupported command.
     * Method can be overwritten to handle Messages in a different class.
     * @param command the command of the message.
     * @param param the parameter of the message. May be null.
     * @return if the message was handled in overridden method.
     */
    protected boolean onUnhandledMessage(int command, Object param) {
        return false;
    }

    /**
     * A Handler class for Messages from native SDL applications.
     * It uses current Activities as target (e.g. for the title).
     * static to prevent implicit references to enclosing object.
     */
    protected static class SDLCommandHandler extends Handler {
        @Override
        public void handleMessage(Message msg) {
            Context context = SDL.getContext();
            if (context == null) {
                Log.e(TAG, "error handling message, getContext() returned null");
                return;
            }
            switch (msg.arg1) {
            case COMMAND_CHANGE_TITLE:
                if (context instanceof Activity) {
                    ((Activity) context).setTitle((String)msg.obj);
                } else {
                    Log.e(TAG, "error handling message, getContext() returned no Activity");
                }
                break;
            case COMMAND_TEXTEDIT_HIDE:
                finishTemporaryIme();
                if (mTextEdit != null) {
                    // Note: On some devices setting view to GONE creates a flicker in landscape.
                    // Setting the View's sizes to 0 is similar to GONE but without the flicker.
                    // The sizes will be set to useful values when the keyboard is shown again.
                    mTextEdit.setLayoutParams(new RelativeLayout.LayoutParams(0, 0));

                    InputMethodManager imm = (InputMethodManager) context.getSystemService(Context.INPUT_METHOD_SERVICE);
                    imm.hideSoftInputFromWindow(mTextEdit.getWindowToken(), 0);

                    // Ending SDL text input must not hide the custom game controls.
                    if (keyboardOption == 3) mScreenKeyboardShown = false;
                }
                break;
            case COMMAND_SET_KEEP_SCREEN_ON:
            {
                if (context instanceof Activity) {
                    Window window = ((Activity) context).getWindow();
                    if (window != null) {
                        if ((msg.obj instanceof Integer) && (((Integer) msg.obj).intValue() != 0)) {
                            window.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
                        } else {
                            window.clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
                        }
                    }
                }
                break;
            }
            case COMMAND_UPDATE_KEYBOARD_VISIBILITY:
            {
                Log.v(TAG, "command update keyboard visibility");
                if (context instanceof Activity) {
                    if (!mScreenKeyboardShown) finishTemporaryIme();
                    if (!mScreenKeyboardShown || mTemporaryIme) mKeyboard.cancelTouches();
                    updateSurfaceSize();
                }
                break;
            }
            default:
                if ((context instanceof SDLActivity) && !((SDLActivity) context).onUnhandledMessage(msg.arg1, msg.obj)) {
                    Log.e(TAG, "error handling message, command is " + msg.arg1);
                }
            }
        }
    }

    // Handler for the messages
    Handler commandHandler = new SDLCommandHandler();

    // Send a message from the SDLMain thread
    boolean sendCommand(int command, Object data) {
        Message msg = commandHandler.obtainMessage();
        msg.arg1 = command;
        msg.obj = data;
        return commandHandler.sendMessage(msg);
    }

    // C functions we call
    public static native int nativeSetupJNI();
    public static native int nativeRunMain(String library, String function, Object arguments);
    public static native void nativeLowMemory();
    public static native void nativeQuit();
    public static native void nativePause();
    public static native void nativeResume();
    public static native void onNativeDropFile(String filename);
    public static native void onNativeResize(int x, int y, int format, float rate);
    public static native void onNativeKeyDown(int keycode);
    public static native void onNativeKeyUp(int keycode);
    public static native void onNativeKeyboardFocusLost();
    public static native void onNativeMouse(int button, int action, float x, float y);
    public static native void nativeTouchScroll(float originX, float originY,
                                                float previousY, float currentY);
    public static native void onNativeTouch(int touchDevId, int pointerFingerId,
                                            int action, float x,
                                            float y, float p);
    public static native void onNativeAccel(float x, float y, float z);
    public static native void onNativeClipboardChanged();
    public static native void onNativeSurfaceChanged();
    public static native void onNativeSurfaceDestroyed();
    public static native String nativeGetHint(String name);

    // CRAWL HACK: Used to save game on pause
    public static native void nativeSaveGame();

    /**
     * This method is called by SDL using JNI.
     */
    public static boolean setActivityTitle(String title) {
        // Called from SDLMain() thread and can't directly affect the view
        return mSingleton.sendCommand(COMMAND_CHANGE_TITLE, title);
    }

    /**
     * This method is called by SDL using JNI.
     * This is a static method for JNI convenience, it calls a non-static method
     * so that is can be overridden
     */
    public static void setOrientation(int w, int h, boolean resizable, String hint)
    {
        if (mSingleton != null) {
            mSingleton.setOrientationBis(w, h, resizable, hint);
        }
    }

    /**
     * This can be overridden
     */
    public void setOrientationBis(int w, int h, boolean resizable, String hint)
    {
      int orientation = -1;

      if (!Objects.equals(hint, "")) {
         if (hint.contains("LandscapeRight") && hint.contains("LandscapeLeft")) {
            orientation = ActivityInfo.SCREEN_ORIENTATION_SENSOR_LANDSCAPE;
         } else if (hint.contains("LandscapeRight")) {
            orientation = ActivityInfo.SCREEN_ORIENTATION_LANDSCAPE;
         } else if (hint.contains("LandscapeLeft")) {
            orientation = ActivityInfo.SCREEN_ORIENTATION_REVERSE_LANDSCAPE;
         } else if (hint.contains("Portrait") && hint.contains("PortraitUpsideDown")) {
            orientation = ActivityInfo.SCREEN_ORIENTATION_SENSOR_PORTRAIT;
         } else if (hint.contains("Portrait")) {
            orientation = ActivityInfo.SCREEN_ORIENTATION_PORTRAIT;
         } else if (hint.contains("PortraitUpsideDown")) {
            orientation = ActivityInfo.SCREEN_ORIENTATION_REVERSE_PORTRAIT;
         }
      }

      /* no valid hint */
      if (orientation == -1) {
         if (resizable) {
            /* no fixed orientation */
         } else {
            if (w > h) {
               orientation = ActivityInfo.SCREEN_ORIENTATION_SENSOR_LANDSCAPE;
            } else {
               orientation = ActivityInfo.SCREEN_ORIENTATION_SENSOR_PORTRAIT;
            }
         }
      }

      Log.v("SDL", "setOrientation() orientation=" + orientation + " width=" + w +" height="+ h +" resizable=" + resizable + " hint=" + hint);
      if (orientation != -1) {
         mSingleton.setRequestedOrientation(orientation);
      }
    }


    /**
     * This method is called by SDL using JNI.
     */
    public static boolean isScreenKeyboardShown()
    {
        if (mTextEdit == null) {
            return false;
        }

        if (!mScreenKeyboardShown) {
            return false;
        }

        InputMethodManager imm = (InputMethodManager) SDL.getContext().getSystemService(Context.INPUT_METHOD_SERVICE);
        return imm.isAcceptingText();
    }

    /**
     * This method is called by SDL using JNI.
     */
    public static boolean sendMessage(int command, int param) {
        if (mSingleton == null) {
            return false;
        }
        return mSingleton.sendCommand(command, Integer.valueOf(param));
    }

    /**
     * This method is called by SDL using JNI.
     */
    public static Context getContext() {
        return SDL.getContext();
    }

    static class ShowTextInputTask implements Runnable {
        /*
         * This is used to regulate the pan&scan method to have some offset from
         * the bottom edge of the input region and the top edge of an input
         * method (soft keyboard)
         */
        static final int HEIGHT_PADDING = 15;

        public int x, y, w, h;

        public ShowTextInputTask(int x, int y, int w, int h) {
            this.x = x;
            this.y = y;
            this.w = w;
            this.h = h;
        }

        @Override
        public void run() {
            RelativeLayout.LayoutParams params = new RelativeLayout.LayoutParams(w, h + HEIGHT_PADDING);
            params.leftMargin = x;
            params.topMargin = y;

            if (mTextEdit == null) {
                mTextEdit = new DummyEdit(SDL.getContext(), keyboardOption);

                mLayout.addView(mTextEdit, params);
            } else {
                mTextEdit.setLayoutParams(params);
            }

            mTextEdit.setVisibility(View.VISIBLE);
            ((DummyEdit) mTextEdit).configureIme(keyboardOption == 3 || mTemporaryIme,
                    mInputContext);
            mTextEdit.requestFocus();

            if (keyboardOption == 3 || mTemporaryIme) {
                InputMethodManager imm = (InputMethodManager) SDL.getContext().getSystemService(Context.INPUT_METHOD_SERVICE);
                View editor = mTextEdit;
                editor.post(() -> {
                    if (editor == mTextEdit && (keyboardOption == 3 || mTemporaryIme)
                            && !imm.showSoftInput(editor, InputMethodManager.SHOW_IMPLICIT)
                            && mTemporaryIme) {
                        finishTemporaryIme();
                    }
                });
            }

            // CRAWL HACK: Custom keyboard
            InputConnection ic = mTextEdit.onCreateInputConnection(new EditorInfo());
            mKeyboard.setInputConnection(ic);
            mKeyboardExtra.setInputConnection(ic);
        }
    }

    /**
     * This method is called by SDL using JNI.
     */
    public static boolean showTextInput(int x, int y, int w, int h) {
        // Transfer the task to the main thread as a Runnable
        return mSingleton.commandHandler.post(new ShowTextInputTask(x, y, w, h));
    }

    // CRAWL HACK: Function used to get the reference display size
    // This method is called using JNI
    public static int jniRefDisplaySize() {
        int width = Resources.getSystem().getDisplayMetrics().widthPixels;
        int height = Resources.getSystem().getDisplayMetrics().heightPixels;
        return Math.min(width, height);
    }

    // Read-only resource metrics can be queried from the native event thread.
    public static float jniDisplayDensity() {
        Context context = getContext();
        if (context == null) {
            return 1.0f;
        }
        float density = context.getResources().getDisplayMetrics().density;
        return density > 0 && !Float.isInfinite(density) ? density : 1.0f;
    }

    // Input context changes presentation, independently of keyboard visibility.
    public static void jniInputContext(int context, int screen, String[] labels, int[] keys,
                                       boolean enteringGame) {
        SDLActivity activity = mSingleton;
        if (activity == null || labels == null || keys == null
                || labels.length != 6 || keys.length != 6) {
            return;
        }
        CountDownLatch ready = enteringGame && keyboardOption == 4 ? new CountDownLatch(1) : null;
        activity.runOnUiThread(() -> {
            if (mSingleton == activity && mKeyboard != null) {
                int previous = mInputContext;
                mInputContext = context;
                if (!DCSSKeyboard.isTextContext(context)) finishTemporaryIme();
                if (mTextEdit instanceof DummyEdit && previous != context) {
                    DummyEdit editor = (DummyEdit) mTextEdit;
                    editor.configureIme(keyboardOption == 3 || mTemporaryIme, context);
                    connectCustomKeyboards(editor);
                    if (keyboardOption == 3 || mTemporaryIme) {
                        InputMethodManager imm = (InputMethodManager) activity.getSystemService(
                                Context.INPUT_METHOD_SERVICE);
                        imm.restartInput(editor);
                    }
                }
                if (enteringGame && context == DCSSKeyboard.CONTEXT_GAME) {
                    mKeyboard.prepareDungeonKeyboard();
                }
                mKeyboard.setInputContext(context, screen, labels, keys);
                // Publish even if switching layouts leaves measured height unchanged.
                if (enteringGame || previous != context) updateSurfaceSize();
            }
            if (ready != null) ready.countDown();
        });
        if (ready != null) {
            // Only the initial compact layout needs to precede native drawing.
            // Never stall a paused Activity waiting for the game thread to save.
            try {
                ready.await(250, TimeUnit.MILLISECONDS);
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }
    }

    public static native void nativeKeyboardKey(int key);
    public static native void nativeResetInputContext();

    private static void connectCustomKeyboards(DummyEdit editor) {
        InputConnection connection = editor.onCreateInputConnection(new EditorInfo());
        if (mKeyboard != null) mKeyboard.setInputConnection(connection);
        if (mKeyboardExtra != null) mKeyboardExtra.setInputConnection(connection);
    }

    // A temporary editor session changes neither the saved keyboard option nor
    // the custom keyboard's measured geometry. Native text input still uses
    // the existing DummyEdit -> SDLInputConnection -> SDL_TEXTINPUT path.
    public static void showTemporarySystemKeyboard() {
        if (mSingleton == null || mTemporaryIme || !DCSSKeyboard.isTextContext(mInputContext)
                || !(keyboardOption == 1 || keyboardOption == 2 || keyboardOption == 4)) {
            return;
        }
        mTemporaryIme = true;
        mTemporaryImeSeen = false;
        mImeUnobscuredHeight = mLayout.getHeight();
        mSingleton.sendCommand(COMMAND_UPDATE_KEYBOARD_VISIBILITY, null);
        new ShowTextInputTask(0, 0, 1, 1).run();
    }

    static void finishTemporaryIme() {
        if (!mTemporaryIme) return;
        mTemporaryIme = false;
        mTemporaryImeSeen = false;
        if (mTextEdit instanceof DummyEdit) {
            DummyEdit editor = (DummyEdit) mTextEdit;
            InputMethodManager imm = (InputMethodManager) editor.getContext().getSystemService(
                    Context.INPUT_METHOD_SERVICE);
            imm.hideSoftInputFromWindow(editor.getWindowToken(), 0);
            editor.configureIme(false, mInputContext);
            connectCustomKeyboards(editor);
        }
        if (mSurface != null) mSurface.requestFocus();
        if (mSingleton != null) {
            mSingleton.sendCommand(COMMAND_UPDATE_KEYBOARD_VISIBILITY, null);
        }
    }

    static boolean consumeTemporaryImeBack(int keyCode, KeyEvent event) {
        if (keyCode != KeyEvent.KEYCODE_BACK || !(mTemporaryIme || mImeBackPending)) {
            return false;
        }
        if (event.getAction() == KeyEvent.ACTION_DOWN) mImeBackPending = true;
        if (event.getAction() == KeyEvent.ACTION_UP) {
            mImeBackPending = false;
            finishTemporaryIme();
        }
        return true;
    }

    // CRAWL HACK: Function used to toggle the keyboard, called using JNI.
    public static boolean jniKeyboardControl(int action) {
        Log.i(TAG, "jniKeyboardControl. Action = " + action);
        if (action == 0) { // Hide keyboard
            mScreenKeyboardShown = false;
        } else if (action == 1) { // Show keyboard
            mScreenKeyboardShown = true;
        } else if (action == 2) { // Toggle keyboard
            mScreenKeyboardShown = !mScreenKeyboardShown;
        }
        mSingleton.sendCommand(COMMAND_UPDATE_KEYBOARD_VISIBILITY, null);
        // This function always shows the system keyboard, it can be hidden with the back key
        if (keyboardOption == 3 && action > 0) {
            mSingleton.commandHandler.post(new ShowTextInputTask((int)mSurface.getX(), (int)mSurface.getY(), mSurface.getWidth(), mSurface.getHeight()));
        }
        return mScreenKeyboardShown;
    }

    public static boolean isTextInputEvent(KeyEvent event) {

        // Key pressed with Ctrl should be sent as SDL_KEYDOWN/SDL_KEYUP and not SDL_TEXTINPUT
        if (android.os.Build.VERSION.SDK_INT >= 11) {
            if (event.isCtrlPressed()) {
                return false;
            }
        }

        return event.isPrintingKey() || event.getKeyCode() == KeyEvent.KEYCODE_SPACE;
    }

    /**
     * This method is called by SDL using JNI.
     */
    public static Surface getNativeSurface() {
        if (SDLActivity.mSurface == null) {
            return null;
        }
        return SDLActivity.mSurface.getNativeSurface();
    }

    // Input

    /**
     * This method is called by SDL using JNI.
     * @return an array which may be empty but is never null.
     */
    public static int[] inputGetInputDeviceIds(int sources) {
        int[] ids = InputDevice.getDeviceIds();
        int[] filtered = new int[ids.length];
        int used = 0;
        for (int i = 0; i < ids.length; ++i) {
            InputDevice device = InputDevice.getDevice(ids[i]);
            if ((device != null) && ((device.getSources() & sources) != 0)) {
                filtered[used++] = device.getId();
            }
        }
        return Arrays.copyOf(filtered, used);
    }

    // APK expansion files support

    /** com.android.vending.expansion.zipfile.ZipResourceFile object or null. */
    private static Object expansionFile;

    /** com.android.vending.expansion.zipfile.ZipResourceFile's getInputStream() or null. */
    private static Method expansionFileMethod;

    /**
     * This method is called by SDL using JNI.
     * @return an InputStream on success or null if no expansion file was used.
     * @throws IOException on errors. Message is set for the SDL error message.
     */
    public static InputStream openAPKExpansionInputStream(String fileName) throws IOException {
        // Get a ZipResourceFile representing a merger of both the main and patch files
        if (expansionFile == null) {
            String mainHint = nativeGetHint("SDL_ANDROID_APK_EXPANSION_MAIN_FILE_VERSION");
            if (mainHint == null) {
                return null; // no expansion use if no main version was set
            }
            String patchHint = nativeGetHint("SDL_ANDROID_APK_EXPANSION_PATCH_FILE_VERSION");
            if (patchHint == null) {
                return null; // no expansion use if no patch version was set
            }

            Integer mainVersion;
            Integer patchVersion;
            try {
                mainVersion = Integer.valueOf(mainHint);
                patchVersion = Integer.valueOf(patchHint);
            } catch (NumberFormatException ex) {
                ex.printStackTrace();
                throw new IOException("No valid file versions set for APK expansion files", ex);
            }

            try {
                // To avoid direct dependency on Google APK expansion library that is
                // not a part of Android SDK we access it using reflection
                expansionFile = Class.forName("com.android.vending.expansion.zipfile.APKExpansionSupport")
                    .getMethod("getAPKExpansionZipFile", Context.class, int.class, int.class)
                    .invoke(null, SDL.getContext(), mainVersion, patchVersion);

                expansionFileMethod = expansionFile.getClass()
                    .getMethod("getInputStream", String.class);
            } catch (Exception ex) {
                ex.printStackTrace();
                expansionFile = null;
                expansionFileMethod = null;
                throw new IOException("Could not access APK expansion support library", ex);
            }
        }

        // Get an input stream for a known file inside the expansion file ZIPs
        InputStream fileStream;
        try {
            fileStream = (InputStream)expansionFileMethod.invoke(expansionFile, fileName);
        } catch (Exception ex) {
            // calling "getInputStream" failed
            ex.printStackTrace();
            throw new IOException("Could not open stream from APK expansion file", ex);
        }

        if (fileStream == null) {
            // calling "getInputStream" was successful but null was returned
            throw new IOException("Could not find path in APK expansion file");
        }

        return fileStream;
    }

    // Messagebox

    /** Result of current messagebox. Also used for blocking the calling thread. */
    protected final int[] messageboxSelection = new int[1];

    /** Id of current dialog. */
    protected int dialogs = 0;

    /**
     * This method is called by SDL using JNI.
     * Shows the messagebox from UI thread and block calling thread.
     * buttonFlags, buttonIds and buttonTexts must have same length.
     * @param buttonFlags array containing flags for every button.
     * @param buttonIds array containing id for every button.
     * @param buttonTexts array containing text for every button.
     * @param colors null for default or array of length 5 containing colors.
     * @return button id or -1.
     */
    public int messageboxShowMessageBox(
            final int flags,
            final String title,
            final String message,
            final int[] buttonFlags,
            final int[] buttonIds,
            final String[] buttonTexts,
            final int[] colors) {

        messageboxSelection[0] = -1;

        // sanity checks

        if ((buttonFlags.length != buttonIds.length) && (buttonIds.length != buttonTexts.length)) {
            return -1; // implementation broken
        }

        // collect arguments for Dialog

        final Bundle args = new Bundle();
        args.putInt("flags", flags);
        args.putString("title", title);
        args.putString("message", message);
        args.putIntArray("buttonFlags", buttonFlags);
        args.putIntArray("buttonIds", buttonIds);
        args.putStringArray("buttonTexts", buttonTexts);
        args.putIntArray("colors", colors);

        // trigger Dialog creation on UI thread

        runOnUiThread(new Runnable() {
            @Override
            public void run() {
                showDialog(dialogs++, args);
            }
        });

        // block the calling thread

        synchronized (messageboxSelection) {
            try {
                messageboxSelection.wait();
            } catch (InterruptedException ex) {
                ex.printStackTrace();
                return -1;
            }
        }

        // return selected value

        return messageboxSelection[0];
    }

    @Override
    protected Dialog onCreateDialog(int ignore, Bundle args) {

        // TODO set values from "flags" to messagebox dialog

        // get colors

        int[] colors = args.getIntArray("colors");
        int backgroundColor;
        int textColor;
        int buttonBorderColor;
        int buttonBackgroundColor;
        int buttonSelectedColor;
        if (colors != null) {
            int i = -1;
            backgroundColor = colors[++i];
            textColor = colors[++i];
            buttonBorderColor = colors[++i];
            buttonBackgroundColor = colors[++i];
            buttonSelectedColor = colors[++i];
        } else {
            backgroundColor = Color.TRANSPARENT;
            textColor = Color.TRANSPARENT;
            buttonBorderColor = Color.TRANSPARENT;
            buttonBackgroundColor = Color.TRANSPARENT;
            buttonSelectedColor = Color.TRANSPARENT;
        }

        // create dialog with title and a listener to wake up calling thread

        final Dialog dialog = new Dialog(this);
        dialog.setTitle(args.getString("title"));
        dialog.setCancelable(false);
        dialog.setOnDismissListener(new DialogInterface.OnDismissListener() {
            @Override
            public void onDismiss(DialogInterface unused) {
                synchronized (messageboxSelection) {
                    messageboxSelection.notify();
                }
            }
        });

        // create text

        TextView message = new TextView(this);
        message.setGravity(Gravity.CENTER);
        message.setText(args.getString("message"));
        if (textColor != Color.TRANSPARENT) {
            message.setTextColor(textColor);
        }

        // create buttons

        int[] buttonFlags = args.getIntArray("buttonFlags");
        int[] buttonIds = args.getIntArray("buttonIds");
        String[] buttonTexts = args.getStringArray("buttonTexts");

        final SparseArray<Button> mapping = new SparseArray<Button>();

        LinearLayout buttons = new LinearLayout(this);
        buttons.setOrientation(LinearLayout.HORIZONTAL);
        buttons.setGravity(Gravity.CENTER);
        for (int i = 0; i < buttonTexts.length; ++i) {
            Button button = new Button(this);
            final int id = buttonIds[i];
            button.setOnClickListener(new View.OnClickListener() {
                @Override
                public void onClick(View v) {
                    messageboxSelection[0] = id;
                    dialog.dismiss();
                }
            });
            if (buttonFlags[i] != 0) {
                // see SDL_messagebox.h
                if ((buttonFlags[i] & 0x00000001) != 0) {
                    mapping.put(KeyEvent.KEYCODE_ENTER, button);
                }
                if ((buttonFlags[i] & 0x00000002) != 0) {
                    mapping.put(KeyEvent.KEYCODE_ESCAPE, button); /* API 11 */
                }
            }
            button.setText(buttonTexts[i]);
            if (textColor != Color.TRANSPARENT) {
                button.setTextColor(textColor);
            }
            if (buttonBorderColor != Color.TRANSPARENT) {
                // TODO set color for border of messagebox button
            }
            if (buttonBackgroundColor != Color.TRANSPARENT) {
                Drawable drawable = button.getBackground();
                if (drawable == null) {
                    // setting the color this way removes the style
                    button.setBackgroundColor(buttonBackgroundColor);
                } else {
                    // setting the color this way keeps the style (gradient, padding, etc.)
                    drawable.setColorFilter(buttonBackgroundColor, PorterDuff.Mode.MULTIPLY);
                }
            }
            if (buttonSelectedColor != Color.TRANSPARENT) {
                // TODO set color for selected messagebox button
            }
            buttons.addView(button);
        }

        // create content

        LinearLayout content = new LinearLayout(this);
        content.setOrientation(LinearLayout.VERTICAL);
        content.addView(message);
        content.addView(buttons);
        if (backgroundColor != Color.TRANSPARENT) {
            content.setBackgroundColor(backgroundColor);
        }

        // add content to dialog and return

        dialog.setContentView(content);
        dialog.setOnKeyListener(new Dialog.OnKeyListener() {
            @Override
            public boolean onKey(DialogInterface d, int keyCode, KeyEvent event) {
                Button button = mapping.get(keyCode);
                if (button != null) {
                    if (event.getAction() == KeyEvent.ACTION_UP) {
                        button.performClick();
                    }
                    return true; // also for ignored actions
                }
                return false;
            }
        });

        return dialog;
    }

    /**
     * This method is called by SDL using JNI.
     */
    public static boolean clipboardHasText() {
        return mClipboardHandler.clipboardHasText();
    }

    /**
     * This method is called by SDL using JNI.
     */
    public static String clipboardGetText() {
        return mClipboardHandler.clipboardGetText();
    }

    /**
     * This method is called by SDL using JNI.
     */
    public static void clipboardSetText(String string) {
        mClipboardHandler.clipboardSetText(string);
    }

    static final int NONE = 0, BOTTOM_DOCK = 1, SIDE_WINGS = 2, OVERLAY_FULL_KB = 3;

    static int controlMode(boolean landscape, boolean custom, boolean compact,
                           boolean collapsed, int overlay) {
        if (!landscape) return custom ? BOTTOM_DOCK : NONE;
        if (collapsed) return NONE;
        if (overlay > 0) return OVERLAY_FULL_KB;
        return custom && compact ? SIDE_WINGS : NONE;
    }

    private static native void nativeSetAndroidLayoutEnv(boolean landscape, int mode,
            int leftWidth, int leftHeight, int rightWidth, int rightHeight,
            int overlayBottomPx, int directSlots);

    public static String jniActionLabel(int screen, int slot, int key) {
        int id = DCSSKeyboard.contextLabelResource(screen, slot, key);
        return id == 0 || mSingleton == null ? "" : mSingleton.getString(id);
    }

    // Hiding the status bar must not discard a physical display cutout.
    static int safeInset(int system, int cutout, boolean hidden) {
        return hidden && cutout == 0 ? 0 : Math.max(system, cutout);
    }

    protected static void updateSurfaceSize() {
        if (mLayout == null || mSurface == null || keyboardsLayout == null
                || mLayout.getWidth() <= 0 || mLayout.getHeight() <= 0) return;
        int width = mLayout.getWidth() - mLayout.getPaddingLeft() - mLayout.getPaddingRight();
        int height = mLayout.getHeight() - mSystemTopInset - mSystemBottomInset;
        if (width <= 0 || height <= 0) return;
        boolean landscape = mLayout.getWidth() > mLayout.getHeight();
        boolean custom = mScreenKeyboardShown
                && (keyboardOption == 1 || keyboardOption == 2 || keyboardOption == 4);
        boolean side = mKeyboard.setWindowGeometry(landscape, width, height,
                mLayout.getPaddingLeft(), mLayout.getPaddingRight());
        // A narrow split uses the stacked HUD and the ordinary six-slot dock.
        if (custom) landscape = side;
        boolean collapsed = custom && !mTemporaryIme && mKeyboard.wingsCollapsed();
        if (mRestoreWings != null)
            mRestoreWings.setVisibility(collapsed ? View.VISIBLE : View.GONE);
        mKeyboard.setVisibility(!custom ? View.GONE
                : collapsed || mTemporaryIme ? View.INVISIBLE : View.VISIBLE);
        boolean extra = mScreenKeyboardShown && !landscape && extraKeyboardOption > 0;
        mKeyboardExtra.setVisibility(!extra ? View.GONE : mTemporaryIme ? View.INVISIBLE : View.VISIBLE);
        keyboardsLayout.setGravity(Gravity.BOTTOM);
        int keyboardHeight = 0;
        if (custom) {
            mKeyboard.measure(View.MeasureSpec.makeMeasureSpec(width, View.MeasureSpec.EXACTLY),
                    View.MeasureSpec.makeMeasureSpec(0, View.MeasureSpec.UNSPECIFIED));
            keyboardHeight = mKeyboard.getMeasuredHeight();
        }
        int ime = Math.max(0, mImeBottomInset - mSystemBottomInset);
        boolean compact = !mTemporaryIme && mKeyboard.usingWings();
        int overlay = landscape && custom && !compact ? keyboardHeight : 0;
        if (landscape && (mTemporaryIme || keyboardOption == 3)) overlay = ime;
        int mode = controlMode(landscape, custom, compact, collapsed, overlay);
        boolean wings = mode == SIDE_WINGS;
        int surfaceHeight = ViewGroup.LayoutParams.MATCH_PARENT;
        if (!landscape && custom) {
            if (mTemporaryIme && !mTemporaryImeSeen && ime == 0) return;
            int reserve = ime > 0 ? ime : mTemporaryIme ? 0 : keyboardHeight;
            surfaceHeight = Math.min(height, Math.max(100, height - reserve));
        }
        ViewGroup.LayoutParams params = mSurface.getLayoutParams();
        if (params.height != surfaceHeight) {
            params.height = surfaceHeight;
            mSurface.setLayoutParams(params);
        }
        // The restore button occupies only the bottom of the left HUD.
        int restoreHeight = collapsed ? mRestoreWings.getLayoutParams().height : 0;
        nativeSetAndroidLayoutEnv(landscape, mode,
                wings ? mKeyboard.leftOccupation() : 0, wings ? keyboardHeight : restoreHeight,
                wings ? mKeyboard.rightOccupation() : 0, wings ? keyboardHeight : 0,
                overlay, wings ? mKeyboard.directSlots() : 6);
    }

}

/**
    Simple runnable to start the SDL application
*/
class SDLMain implements Runnable {
    @Override
    public void run() {
        // Runs SDL_main()
        String library = SDLActivity.mSingleton.getMainSharedObject();
        String function = SDLActivity.mSingleton.getMainFunction();
        String[] arguments = SDLActivity.mSingleton.getArguments();

        Log.v("SDL", "Running main function " + function + " from library " + library);
        SDLActivity.nativeRunMain(library, function, arguments);

        Log.v("SDL", "Finished main function");
    }
}


/**
    SDLSurface. This is what we draw on, so we need to know when it's created
    in order to do anything useful.

    Because of this, that's where we set up the SDL thread
*/
class SDLSurface extends SurfaceView implements SurfaceHolder.Callback,
    View.OnKeyListener, View.OnTouchListener, SensorEventListener  {

    // Sensors
    protected static SensorManager mSensorManager;
    protected static Display mDisplay;

    // Keep track of the surface size to normalize touch events
    protected static float mWidth, mHeight;

    // CRAWL HACK: Keep track of scroll status
    protected static boolean scrolling;

    // CRAWL HACK: Long press as right click
    private long touchStart = 0L;
    private float touchStartX;
    private float touchStartY;
    private float touchLastY;
    private boolean touchMoved;
    private boolean longPressReady;
    private final Runnable longPressFeedback = () -> {
        if (touchStart != 0L && !touchMoved && !scrolling) {
            longPressReady = true;
            performHapticFeedback(HapticFeedbackConstants.LONG_PRESS);
        }
    };

    void cancelTouch() {
        removeCallbacks(longPressFeedback);
        touchStart = 0L;
        touchMoved = false;
        longPressReady = false;
    }

    private boolean exceededTouchSlop(MotionEvent event) {
        int slop = ViewConfiguration.get(getContext()).getScaledTouchSlop();
        // Batched motion can leave the target and return before delivery.
        for (int i = 0; i <= event.getHistorySize(); i++) {
            float x = i == event.getHistorySize() ? event.getX() : event.getHistoricalX(i);
            float y = i == event.getHistorySize() ? event.getY() : event.getHistoricalY(i);
            float dx = x - touchStartX;
            float dy = y - touchStartY;
            if (dx * dx + dy * dy > slop * slop) {
                return true;
            }
        }
        return false;
    }

    // Startup
    public SDLSurface(Context context) {
        super(context);
        getHolder().addCallback(this);

        setFocusable(true);
        setFocusableInTouchMode(true);
        requestFocus();
        setOnKeyListener(this);
        setOnTouchListener(this);

        mDisplay = ((WindowManager)context.getSystemService(Context.WINDOW_SERVICE)).getDefaultDisplay();
        mSensorManager = (SensorManager)context.getSystemService(Context.SENSOR_SERVICE);

        if (Build.VERSION.SDK_INT >= 12) {
            setOnGenericMotionListener(new SDLGenericMotionListener_API12());
        }

        // Some arbitrary defaults to avoid a potential division by zero
        mWidth = 1.0f;
        mHeight = 1.0f;
    }

    public void handlePause() {
        cancelTouch();
        enableSensor(Sensor.TYPE_ACCELEROMETER, false);
    }

    public void handleResume() {
        setFocusable(true);
        setFocusableInTouchMode(true);
        requestFocus();
        setOnKeyListener(this);
        setOnTouchListener(this);
        enableSensor(Sensor.TYPE_ACCELEROMETER, true);
    }

    public Surface getNativeSurface() {
        return getHolder().getSurface();
    }

    // Called when we have a valid drawing surface
    @Override
    public void surfaceCreated(SurfaceHolder holder) {
        Log.v("SDL", "surfaceCreated()");
        holder.setType(SurfaceHolder.SURFACE_TYPE_GPU);
    }

    // Called when we lose the surface
    @Override
    public void surfaceDestroyed(SurfaceHolder holder) {
        Log.v("SDL", "surfaceDestroyed()");

        // Transition to pause, if needed
        SDLActivity.mNextNativeState = SDLActivity.NativeState.PAUSED;
        SDLActivity.handleNativeState();

        SDLActivity.mIsSurfaceReady = false;
        SDLActivity.onNativeSurfaceDestroyed();
    }

    // Called when the surface is resized
    @Override
    public void surfaceChanged(SurfaceHolder holder,
                               int format, int width, int height) {
        Log.v("SDL", "surfaceChanged()");

        int sdlFormat = 0x15151002; // SDL_PIXELFORMAT_RGB565 by default
        switch (format) {
        case PixelFormat.A_8:
            Log.v("SDL", "pixel format A_8");
            break;
        case PixelFormat.LA_88:
            Log.v("SDL", "pixel format LA_88");
            break;
        case PixelFormat.L_8:
            Log.v("SDL", "pixel format L_8");
            break;
        case PixelFormat.RGBA_4444:
            Log.v("SDL", "pixel format RGBA_4444");
            sdlFormat = 0x15421002; // SDL_PIXELFORMAT_RGBA4444
            break;
        case PixelFormat.RGBA_5551:
            Log.v("SDL", "pixel format RGBA_5551");
            sdlFormat = 0x15441002; // SDL_PIXELFORMAT_RGBA5551
            break;
        case PixelFormat.RGBA_8888:
            Log.v("SDL", "pixel format RGBA_8888");
            sdlFormat = 0x16462004; // SDL_PIXELFORMAT_RGBA8888
            break;
        case PixelFormat.RGBX_8888:
            Log.v("SDL", "pixel format RGBX_8888");
            sdlFormat = 0x16261804; // SDL_PIXELFORMAT_RGBX8888
            break;
        case PixelFormat.RGB_332:
            Log.v("SDL", "pixel format RGB_332");
            sdlFormat = 0x14110801; // SDL_PIXELFORMAT_RGB332
            break;
        case PixelFormat.RGB_565:
            Log.v("SDL", "pixel format RGB_565");
            sdlFormat = 0x15151002; // SDL_PIXELFORMAT_RGB565
            break;
        case PixelFormat.RGB_888:
            Log.v("SDL", "pixel format RGB_888");
            // Not sure this is right, maybe SDL_PIXELFORMAT_RGB24 instead?
            sdlFormat = 0x16161804; // SDL_PIXELFORMAT_RGB888
            break;
        default:
            Log.v("SDL", "pixel format unknown " + format);
            break;
        }

        mWidth = width;
        mHeight = height;
        SDLActivity.onNativeResize(width, height, sdlFormat, mDisplay.getRefreshRate());
        Log.v("SDL", "Window size: " + width + "x" + height);

        // The Surface may be shorter than its portrait parent. Multi-window
        // can also override a requested lock. Accept every valid Surface and
        // let the outer layout decide which controls fit.
        SDLActivity.updateSurfaceSize();

        /* Surface is ready */
        SDLActivity.mIsSurfaceReady = true;

        /* If the surface has been previously destroyed by onNativeSurfaceDestroyed, recreate it here */
        SDLActivity.onNativeSurfaceChanged();

        SDLActivity.handleNativeState();

        // Refresh custom keyboard visibility after Surface recreation.
        SDLActivity.mSingleton.sendCommand(SDLActivity.COMMAND_UPDATE_KEYBOARD_VISIBILITY, null);
    }

    // Key events
    @Override
    public boolean onKey(View  v, int keyCode, KeyEvent event) {
        // Dispatch the different events depending on where they come from
        // Some SOURCE_JOYSTICK, SOURCE_DPAD or SOURCE_GAMEPAD are also SOURCE_KEYBOARD
        // So, we try to process them as JOYSTICK/DPAD/GAMEPAD events first, if that fails we try them as KEYBOARD
        //
        // Furthermore, it's possible a game controller has SOURCE_KEYBOARD and
        // SOURCE_JOYSTICK, while its key events arrive from the keyboard source
        // So, retrieve the device itself and check all of its sources
        if (SDLControllerManager.isDeviceSDLJoystick(event.getDeviceId())) {
            // Note that we process events with specific key codes here
            if (event.getAction() == KeyEvent.ACTION_DOWN) {
                if (SDLControllerManager.onNativePadDown(event.getDeviceId(), keyCode) == 0) {
                    return true;
                }
            } else if (event.getAction() == KeyEvent.ACTION_UP) {
                if (SDLControllerManager.onNativePadUp(event.getDeviceId(), keyCode) == 0) {
                    return true;
                }
            }
        }

        if ((event.getSource() & InputDevice.SOURCE_KEYBOARD) != 0) {
            if (event.getAction() == KeyEvent.ACTION_DOWN) {
                //Log.v("SDL", "key down: " + keyCode);
                SDLActivity.onNativeKeyDown(keyCode);
                return true;
            }
            else if (event.getAction() == KeyEvent.ACTION_UP) {
                //Log.v("SDL", "key up: " + keyCode);
                SDLActivity.onNativeKeyUp(keyCode);
                return true;
            }
        }

        if ((event.getSource() & InputDevice.SOURCE_MOUSE) != 0) {
            // on some devices key events are sent for mouse BUTTON_BACK/FORWARD presses
            // they are ignored here because sending them as mouse input to SDL is messy
            if ((keyCode == KeyEvent.KEYCODE_BACK) || (keyCode == KeyEvent.KEYCODE_FORWARD)) {
                switch (event.getAction()) {
                case KeyEvent.ACTION_DOWN:
                case KeyEvent.ACTION_UP:
                    // mark the event as handled or it will be handled by system
                    // handling KEYCODE_BACK by system will call onBackPressed()
                    return true;
                }
            }
        }

        return false;
    }

    // Touch events
    @Override
    public boolean onTouch(View v, MotionEvent event) {
        /* Ref: http://developer.android.com/training/gestures/multi.html */
        int pointerCount = event.getPointerCount();
        int action = event.getActionMasked();
        int mouseButton;

        // !!! FIXME: dump this SDK check after 2.0.4 ships and require API14.
        if (event.isFromSource(InputDevice.SOURCE_MOUSE) && SDLActivity.mSeparateMouseAndTouch) {
            if (Build.VERSION.SDK_INT < 14) {
                mouseButton = 1; // all mouse buttons are the left button
            } else {
                try {
                    mouseButton = (Integer) event.getClass().getMethod("getButtonState").invoke(event);
                } catch(Exception e) {
                    mouseButton = 1;    // oh well.
                }
            }
            // CRAWL HACK: Fix touchpad scrolling
            if (action == MotionEvent.ACTION_MOVE && mouseButton == 0) {
                int historySize = event.getHistorySize();
                if (historySize > 0) {
                    float scroll = event.getY(0) - event.getHistoricalY(0, 0);
                    SDLActivity.onNativeMouse(MotionEvent.BUTTON_PRIMARY, MotionEvent.ACTION_SCROLL, 0, scroll*0.1f);
                }
            } else {
                SDLActivity.onNativeMouse(mouseButton, action, event.getX(0), event.getY(0));
            }
        } else {
            switch(action) {
                case MotionEvent.ACTION_MOVE:

                    // CRAWL HACK: Scroll with 2 fingers
                    if (pointerCount > 1) {
                        int historySize = event.getHistorySize();
                        if (historySize > 0) {
                            float scroll0 = event.getY(0) - event.getHistoricalY(0, 0);
                            float scroll1 = event.getY(1) - event.getHistoricalY(1, 0);
                            if ((scroll0 * scroll1) > 0) { // Both are positive or negative
                                SDLActivity.onNativeMouse(MotionEvent.BUTTON_PRIMARY, MotionEvent.ACTION_SCROLL, 0, scroll0*0.1f);
                            }
                        }
                        return true;
                    }

                    // One finger uses the touch-only Scroller route. Keep the
                    // origin fixed even when the finger leaves the list.
                    if (!scrolling && touchStart != 0L) {
                        if (exceededTouchSlop(event)) {
                            touchMoved = true;
                            removeCallbacks(longPressFeedback);
                        }
                        if (touchMoved) {
                            SDLActivity.nativeTouchScroll(touchStartX, touchStartY,
                                    touchLastY, event.getY());
                            touchLastY = event.getY();
                        }
                    }
                    break;

                // CRAWL HACK: Start scrolling
                //case MotionEvent.ACTION_POINTER_UP:
                case MotionEvent.ACTION_POINTER_DOWN:
                    cancelTouch();
                    scrolling = true;
                    break;

                // CRAWL HACK: Long press as right click
                case MotionEvent.ACTION_DOWN:
                    cancelTouch();
                    scrolling = false;
                    touchStart = event.getEventTime();
                    touchStartX = event.getX();
                    touchStartY = event.getY();
                    touchLastY = touchStartY;
                    // Hover feedback only. Sending Down now would activate
                    // checkboxes and map commands before a swipe is resolved.
                    SDLActivity.onNativeMouse(0, MotionEvent.ACTION_MOVE, touchStartX, touchStartY);
                    postDelayed(longPressFeedback, ViewConfiguration.getLongPressTimeout());
                    break;

                // CRAWL HACK: Long press as right click
                case MotionEvent.ACTION_UP:
                    if (!scrolling && !touchMoved && touchStart != 0L) {
                        if (!exceededTouchSlop(event)) {
                            int button = longPressReady ? MotionEvent.BUTTON_SECONDARY
                                    : MotionEvent.BUTTON_PRIMARY;
                            SDLActivity.onNativeMouse(button, MotionEvent.ACTION_DOWN,
                                    touchStartX, touchStartY);
                            SDLActivity.onNativeMouse(0, MotionEvent.ACTION_UP,
                                    touchStartX, touchStartY);
                        }
                    }
                    scrolling = false;
                    cancelTouch();
                    break;

                case MotionEvent.ACTION_CANCEL:
                    // CRAWL HACK: Stop actions
                    scrolling = false;
                    cancelTouch();
                    break;

                default:
                    break;
            }
        }

        return true;
   }

    // Sensor events
    public void enableSensor(int sensortype, boolean enabled) {
        // TODO: This uses getDefaultSensor - what if we have >1 accels?
        if (enabled) {
            mSensorManager.registerListener(this,
                            mSensorManager.getDefaultSensor(sensortype),
                            SensorManager.SENSOR_DELAY_GAME, null);
        } else {
            mSensorManager.unregisterListener(this,
                            mSensorManager.getDefaultSensor(sensortype));
        }
    }

    @Override
    public void onAccuracyChanged(Sensor sensor, int accuracy) {
        // TODO
    }

    @Override
    public void onSensorChanged(SensorEvent event) {
        if (event.sensor.getType() == Sensor.TYPE_ACCELEROMETER) {
            float x, y;
            switch (mDisplay.getRotation()) {
                case Surface.ROTATION_90:
                    x = -event.values[1];
                    y = event.values[0];
                    break;
                case Surface.ROTATION_270:
                    x = event.values[1];
                    y = -event.values[0];
                    break;
                case Surface.ROTATION_180:
                    x = -event.values[1];
                    y = -event.values[0];
                    break;
                default:
                    x = event.values[0];
                    y = event.values[1];
                    break;
            }
            SDLActivity.onNativeAccel(-x / SensorManager.GRAVITY_EARTH,
                                      y / SensorManager.GRAVITY_EARTH,
                                      event.values[2] / SensorManager.GRAVITY_EARTH);
        }
    }
}

/* This is a fake invisible editor view that receives the input and defines the
 * pan&scan region
 */
class DummyEdit extends View implements View.OnKeyListener {
    SDLInputConnection ic;
    private boolean imeEnabled;
    private int inputContext = -1;

    public DummyEdit(Context context, int keyboardOption) {
        super(context);
        configureIme(keyboardOption == 3, -1);
        setOnKeyListener(this);
    }

    void configureIme(boolean enabled, int context) {
        if (imeEnabled != enabled || inputContext != context) {
            if (ic != null) ic.deactivate();
            ic = null;
        }
        imeEnabled = enabled;
        inputContext = context;
        if (!enabled) clearFocus();
        setFocusableInTouchMode(enabled);
        setFocusable(enabled);
    }

    @Override
    public boolean onCheckIsTextEditor() {
        return true;
    }

    @Override
    public boolean onKey(View v, int keyCode, KeyEvent event) {
        /*
         * This handles the hardware keyboard input
         */
        if (event.getAction() == KeyEvent.ACTION_DOWN) {
            if (SDLActivity.isTextInputEvent(event)) {
                ic.commitText(String.valueOf((char) event.getUnicodeChar()), 1);
            }
            SDLActivity.onNativeKeyDown(keyCode);
            return true;
        } else if (event.getAction() == KeyEvent.ACTION_UP) {
            SDLActivity.onNativeKeyUp(keyCode);
            return true;
        }
        return false;
    }

    //
    @Override
    public boolean onKeyPreIme (int keyCode, KeyEvent event) {
        if (SDLActivity.consumeTemporaryImeBack(keyCode, event)) return true;
        // As seen on StackOverflow: http://stackoverflow.com/questions/7634346/keyboard-hide-event
        // FIXME: Discussion at http://bugzilla.libsdl.org/show_bug.cgi?id=1639
        // FIXME: This is not a 100% effective solution to the problem of detecting if the keyboard is showing or not
        // FIXME: A more effective solution would be to assume our Layout to be RelativeLayout or LinearLayout
        // FIXME: And determine the keyboard presence doing this: http://stackoverflow.com/questions/2150078/how-to-check-visibility-of-software-keyboard-in-android
        // FIXME: An even more effective way would be if Android provided this out of the box, but where would the fun be in that :)
        // CRAWL HACK: This breaks the input
        /*if (event.getAction()==KeyEvent.ACTION_UP && keyCode == KeyEvent.KEYCODE_BACK) {
            if (SDLActivity.mTextEdit != null && SDLActivity.mTextEdit.getVisibility() == View.VISIBLE) {
                SDLActivity.onNativeKeyboardFocusLost();
            }
        }*/
        return super.onKeyPreIme(keyCode, event);
    }

    @Override
    public InputConnection onCreateInputConnection(EditorInfo outAttrs) {
        if (ic == null) ic = createInputConnection();

        if (inputContext == DCSSKeyboard.CONTEXT_NUMBER) {
            outAttrs.inputType = InputType.TYPE_CLASS_NUMBER
                    | InputType.TYPE_NUMBER_FLAG_SIGNED | InputType.TYPE_NUMBER_FLAG_DECIMAL;
        } else {
            // Visible-password mode suppresses candidate composition on some
            // IMEs. Keep that legacy command-mode setting only outside text.
            outAttrs.inputType = InputType.TYPE_CLASS_TEXT
                    | (DCSSKeyboard.isTextContext(inputContext) ? 0
                    : InputType.TYPE_TEXT_VARIATION_VISIBLE_PASSWORD);
        }
        outAttrs.imeOptions = EditorInfo.IME_FLAG_NO_EXTRACT_UI
                | EditorInfo.IME_FLAG_NO_FULLSCREEN | EditorInfo.IME_ACTION_DONE;

        return ic;
    }

    protected SDLInputConnection createInputConnection() {
        return new SDLInputConnection(this, true);
    }
}

class SDLInputConnection extends BaseInputConnection {
    private boolean active = true;
    private final View targetView;
    private boolean pendingComposition;

    public SDLInputConnection(View targetView, boolean fullEditor) {
        super(targetView, fullEditor);
        this.targetView = targetView;
    }

    void deactivate() {
        active = false;
        pendingComposition = false;
        super.finishComposingText();
        getEditable().clear();
    }

    protected void sendNativeKeyEvent(KeyEvent event) {
        if (event.getAction() == KeyEvent.ACTION_DOWN) SDLActivity.onNativeKeyDown(event.getKeyCode());
        else if (event.getAction() == KeyEvent.ACTION_UP) SDLActivity.onNativeKeyUp(event.getKeyCode());
    }

    @Override
    public boolean sendKeyEvent(KeyEvent event) {
        if (!active) return false;
        /*
         * This handles the keycodes from soft keyboard (and IME-translated input from hardkeyboard)
         */
        int keyCode = event.getKeyCode();
        if (event.getAction() == KeyEvent.ACTION_DOWN) {
            if (SDLActivity.isTextInputEvent(event)) {
                commitText(String.valueOf((char) event.getUnicodeChar()), 1);
            }
            sendNativeKeyEvent(event);
            return true;
        } else if (event.getAction() == KeyEvent.ACTION_UP) {
            sendNativeKeyEvent(event);
            return true;
        }
        return super.sendKeyEvent(event);
    }

    @Override
    public boolean commitText(CharSequence text, int newCursorPosition) {
        if (!active) return false;
        pendingComposition = false;
        nativeCommitText(text.toString(), newCursorPosition);

        return super.commitText(text, newCursorPosition);
    }

    @Override
    public boolean setComposingText(CharSequence text, int newCursorPosition) {
        if (!active) return false;
        nativeSetComposingText(text.toString(), newCursorPosition);
        boolean accepted = super.setComposingText(text, newCursorPosition);
        if (accepted) pendingComposition = true;
        return accepted;
    }

    @Override
    public boolean setComposingRegion(int start, int end) {
        if (!active || !pendingComposition) return false;
        Editable text = getEditable();
        int first = Math.min(start, end);
        int last = Math.max(start, end);
        // SDL gives no acknowledgement of native field filtering, capacity,
        // or cursor moves. Editable cannot safely identify committed native
        // text for reconversion. Only retag the exact uncommitted candidate;
        // rejecting another region must leave that candidate untouched.
        if (first < 0 || first != getComposingSpanStart(text)
                || last != getComposingSpanEnd(text)) return false;
        return super.setComposingRegion(first, last);
    }

    public void nativeCommitText(String text, int newCursorPosition) {
        // SDL's bundled String JNI path uses modified UTF-8 and truncates a
        // whole commit to one event. Send real UTF-8 through Crawl's bridge;
        // it splits long commits without splitting a Unicode character.
        nativeCommitUtf8(text.getBytes(java.nio.charset.StandardCharsets.UTF_8));
    }

    protected native void nativeCommitUtf8(byte[] text);

    public native void nativeSetComposingText(String text, int newCursorPosition);

    @Override
    public boolean finishComposingText() {
        if (!active) return false;
        Editable text = getEditable();
        int start = getComposingSpanStart(text);
        int end = getComposingSpanEnd(text);
        if (pendingComposition) {
            // Some IMEs finalize the existing composition without a separate
            // commitText callback. A region merely tagged by setComposingRegion
            // is already committed and must never be sent a second time.
            nativeCommitText(start >= 0 && end > start
                    ? text.subSequence(start, end).toString() : "", 1);
        }
        pendingComposition = false;
        nativeSetComposingText("", 0);
        return super.finishComposingText();
    }

    @Override
    public boolean performEditorAction(int actionCode) {
        if (!active) return false;
        if (actionCode == EditorInfo.IME_ACTION_NONE) return false;
        finishComposingText();
        return sendKeyEvent(new KeyEvent(KeyEvent.ACTION_DOWN, KeyEvent.KEYCODE_ENTER))
                && sendKeyEvent(new KeyEvent(KeyEvent.ACTION_UP, KeyEvent.KEYCODE_ENTER));
    }

    @Override
    public boolean performContextMenuAction(int id) {
        if (!active) return false;
        if (id == android.R.id.paste || id == android.R.id.pasteAsPlainText) {
            ClipboardManager clipboard = (ClipboardManager) targetView.getContext()
                    .getSystemService(Context.CLIPBOARD_SERVICE);
            ClipData clip = clipboard.getPrimaryClip();
            if (clip == null || clip.getItemCount() == 0) return false;
            CharSequence text = clip.getItemAt(0).coerceToText(targetView.getContext());
            return text != null && commitText(text, 1);
        }
        return super.performContextMenuAction(id);
    }

    private void deleteNativeCharacters(int before, int after) {
        for (int i = 0; i < before; ++i) {
            sendKeyEvent(new KeyEvent(KeyEvent.ACTION_DOWN, KeyEvent.KEYCODE_DEL));
            sendKeyEvent(new KeyEvent(KeyEvent.ACTION_UP, KeyEvent.KEYCODE_DEL));
        }
        for (int i = 0; i < after; ++i) {
            sendKeyEvent(new KeyEvent(KeyEvent.ACTION_DOWN, KeyEvent.KEYCODE_FORWARD_DEL));
            sendKeyEvent(new KeyEvent(KeyEvent.ACTION_UP, KeyEvent.KEYCODE_FORWARD_DEL));
        }
    }

    @Override
    public boolean deleteSurroundingText(int beforeLength, int afterLength) {
        if (!active || beforeLength < 0 || afterLength < 0) return false;
        Editable text = getEditable();
        int start = Math.max(0, Math.min(Selection.getSelectionStart(text),
                Selection.getSelectionEnd(text)));
        int end = Math.max(start, Math.max(Selection.getSelectionStart(text),
                Selection.getSelectionEnd(text)));
        int composingStart = getComposingSpanStart(text);
        int composingEnd = getComposingSpanEnd(text);
        if (composingStart >= 0 && composingEnd >= 0) {
            start = Math.min(start, composingStart);
            end = Math.max(end, composingEnd);
        }
        int beforeStart = Math.max(0, start - beforeLength);
        int afterEnd = Math.min(text.length(), end + afterLength);
        // SDL consumes Unicode characters, whereas this API counts UTF-16
        // units. Preserve backspace for native prefill not mirrored by IME.
        int before = Character.codePointCount(text, beforeStart, start)
                + Math.max(0, beforeLength - start);
        int after = Character.codePointCount(text, end, afterEnd)
                + Math.max(0, afterLength - (text.length() - end));
        deleteNativeCharacters(before, after);
        return super.deleteSurroundingText(beforeLength, afterLength);
    }

    @Override
    public boolean deleteSurroundingTextInCodePoints(int beforeLength, int afterLength) {
        if (!active || beforeLength < 0 || afterLength < 0) return false;
        deleteNativeCharacters(beforeLength, afterLength);
        return super.deleteSurroundingTextInCodePoints(beforeLength, afterLength);
    }
}

interface SDLClipboardHandler {

    public boolean clipboardHasText();
    public String clipboardGetText();
    public void clipboardSetText(String string);

}


class SDLClipboardHandler_API11 implements
    SDLClipboardHandler,
    android.content.ClipboardManager.OnPrimaryClipChangedListener {

    protected android.content.ClipboardManager mClipMgr;

    SDLClipboardHandler_API11() {
       mClipMgr = (android.content.ClipboardManager) SDL.getContext().getSystemService(Context.CLIPBOARD_SERVICE);
       mClipMgr.addPrimaryClipChangedListener(this);
    }

    @Override
    public boolean clipboardHasText() {
       return mClipMgr.hasText();
    }

    @Override
    public String clipboardGetText() {
        CharSequence text;
        text = mClipMgr.getText();
        if (text != null) {
           return text.toString();
        }
        return null;
    }

    @Override
    public void clipboardSetText(String string) {
       mClipMgr.removePrimaryClipChangedListener(this);
       mClipMgr.setText(string);
       mClipMgr.addPrimaryClipChangedListener(this);
    }

    @Override
    public void onPrimaryClipChanged() {
        SDLActivity.onNativeClipboardChanged();
    }

}

class SDLClipboardHandler_Old implements
    SDLClipboardHandler {

    protected android.text.ClipboardManager mClipMgrOld;

    SDLClipboardHandler_Old() {
       mClipMgrOld = (android.text.ClipboardManager) SDL.getContext().getSystemService(Context.CLIPBOARD_SERVICE);
    }

    @Override
    public boolean clipboardHasText() {
       return mClipMgrOld.hasText();
    }

    @Override
    public String clipboardGetText() {
       CharSequence text;
       text = mClipMgrOld.getText();
       if (text != null) {
          return text.toString();
       }
       return null;
    }

    @Override
    public void clipboardSetText(String string) {
       mClipMgrOld.setText(string);
    }
}
