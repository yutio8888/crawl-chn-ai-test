package org.develz.crawl;

import android.annotation.SuppressLint;
import android.content.Context;
import android.graphics.Color;
import android.os.Handler;
import android.os.Looper;
import android.util.AttributeSet;
import android.util.Log;
import android.view.HapticFeedbackConstants;
import android.view.LayoutInflater;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.RelativeLayout;

import androidx.core.content.ContextCompat;

import java.util.HashSet;
import java.util.IdentityHashMap;
import java.util.Map;
import java.util.Set;


public class DCSSKeyboard extends DCSSKeyboardBase implements View.OnClickListener {

    static final int MINIMUM_TOUCH_TARGET_DP = 48;
    // Holding the compact auto-fight key keeps attacking without repeated
    // taps. One repeat per interval keeps the queue close to the game's own
    // pace, and the cap bounds a finger that never lifts.
    static final long AUTOFIGHT_REPEAT_INTERVAL_MS = 300;
    static final int AUTOFIGHT_MAX_REPEATS = 60;
    public static final int CONTEXT_GAME = 0;
    // ui::INPUT_MORE_KEY: CK_F10, which cio.h numbers down from
    // CK_F15 = -279 on every non-Windows build. Opens the native list of
    // the page's remaining actions.
    private static final int KEY_MORE = -274;
    static final int INPUT_MORE_KEY = KEY_MORE;
    static final int STYLE_NEUTRAL = 0;
    static final int STYLE_DPAD = 1;
    static final int STYLE_EXPLORE = 2;
    static final int STYLE_COMBAT = 3;
    static final int STYLE_MAGIC = 4;
    static final int STYLE_BRONZE = 5;
    public static final int CONTEXT_NAVIGATION = 1;
    public static final int CONTEXT_TEXT = 2;
    public static final int CONTEXT_NUMBER = 3;
    private int inputContext = -1;
    private final Handler autofightHandler = new Handler(Looper.getMainLooper());
    private final RepeatController<Button> autofightRepeat = new RepeatController<>(
            new RepeatScheduler() {
                @Override
                public void schedule(long delayMs, Runnable task) {
                    autofightHandler.postDelayed(task, delayMs);
                }

                @Override
                public void cancel() {
                    autofightHandler.removeCallbacksAndMessages(null);
                }
            });
    private int keyboardMode;
    private boolean transparentMode;
    private boolean manualFull;
    private View layoutBeforeText;
    private boolean manualFullBeforeText;
    private Runnable systemKeyboardAction;
    private final Button[] contextButtons = new Button[6];
    private final Map<Button, CharSequence> fixedLabels = new IdentityHashMap<>();
    private final Map<Button, Integer> portraitStyles = new IdentityHashMap<>();
    private int requestedKeyHeight;
    private final WindowGeometry window = new WindowGeometry();
    private int wingWidth;
    private int directSlots = 6;
    private LinearLayout leftPanel, rightPanel;
    private Runnable geometryChanged;

    public void setGeometryListener(Runnable listener) {
        geometryChanged = listener;
    }

    public void cancelTouches() {
        stopAutofightRepeat();
        cancelPendingInputEvents();
        MotionEvent cancel = MotionEvent.obtain(0, 0, MotionEvent.ACTION_CANCEL, 0, 0, 0);
        dispatchTouchEvent(cancel);
        cancel.recycle();
        for (Button button : buttonList) {
            button.cancelLongPress();
            button.setPressed(false);
        }
    }

    // The root, never the SDL Surface cropped by a previous dock, owns
    // orientation and the safe dimensions used to fit both panels.
    static final class WindowGeometry {
        int width, height, leftEdge, rightEdge;
        int configuredWidth = -1;
        boolean landscape, collapsed;

        boolean update(boolean wide, int w, int h, int left, int right, float density) {
            int center = w - left - right - 2 * wingWidth(w, h, left + right, density);
            // Keep at least 17 compact cells across. On taller folds, prefer
            // docking if even the space above a five-row dock would be wider.
            int minimum = Math.max(Math.round(17 * 14 * density),
                    Math.min(Math.round(17 * 24 * density), h - Math.round(5 * 48 * density)));
            boolean side = wide && center >= minimum && h >= 5 * 48 * density;
            if (width == w && height == h && leftEdge == left && rightEdge == right
                    && landscape == side) return false;
            configuredWidth = -1;
            width = w;
            height = h;
            leftEdge = left;
            rightEdge = right;
            landscape = side;
            if (!side) collapsed = false;
            return true;
        }

        boolean expandKey(boolean hold, Runnable openFull) {
            if (hold && !landscape) return false;
            if (hold) collapsed = true;
            else if (!collapsed) openFull.run();
            return true;
        }

        int dockRowLimit(float density, int context) {
            // In a short split keep room for the dungeon and HUD even if
            // the saved size came from a much taller display.
            if (height <= 0) return Integer.MAX_VALUE;
            if (landscape) {
                // Leave room for the native prompt and input line. Only
                // text and number entry add a fifth row for the IME.
                int rows = toolbarVisibility(true, context) == View.GONE ? 4 : 5;
                return Math.max(1, (height - Math.round(80 * density)) / rows);
            }
            int reserve = Math.min(height / 2, Math.round(120 * density));
            return Math.max(1, (height - reserve) / 5);
        }

        void restore() {
            collapsed = false;
        }
    }

    public boolean setWindowGeometry(boolean wide, int width, int height,
                                     int leftInset, int rightInset) {
        int edge = dp(8);
        if (window.update(wide, width, height, Math.max(0, edge - leftInset),
                Math.max(0, edge - rightInset), getResources().getDisplayMetrics().density)) {
            cancelTouches();
            updateTextToolbar();
            requestLayout();
        }
        return window.landscape;
    }

    public boolean wingsCollapsed() {
        return usingWings() && window.collapsed;
    }

    public void restoreWings() {
        window.restore();
        if (geometryChanged != null) geometryChanged.run();
    }

    public boolean usingWings() {
        return window.landscape && keyboardMobile.getVisibility() == VISIBLE;
    }

    public int leftOccupation() { return wingWidth + window.leftEdge; }
    public int rightOccupation() { return wingWidth + window.rightEdge; }
    public int directSlots() { return directSlots; }

    private int dp(int value) {
        return Math.round(value * getResources().getDisplayMetrics().density);
    }

    static int wingColumns(int measuredLines) {
        return measuredLines > 2 ? 2 : 3;
    }

    // Fixed keys in keyboard_mobile.xml order (5, 6, 6 keys).
    private static final int[][] RIGHT_ROWS = {
            {8, 9},    // Inventory, pickup
            {3, 4, 10} // Explore/OK, auto-fight, auto-fire
    };
    private static final int[] LEFT_ROW_STARTS = {14, 0, 5, 11};

    static int wingKeyIndex(int side, int row, int column) {
        if (side == 0) return LEFT_ROW_STARTS[row] + column;
        return RIGHT_ROWS[row][column];
    }

    private final Button[] mobileKeys = new Button[17];
    private final float[] portraitWeights = new float[mobileKeys.length];
    private final LinearLayout[] portraitRows = new LinearLayout[3];
    private LinearLayout contextRows;

    // Keyboards
    private final View keyboardLower;
    private final View keyboardUpper;
    private final View keyboardCtrl;
    private final View keyboardNumeric;
    private final View keyboardMobile;
    private final View compactToggle;

    // Constructors
    public DCSSKeyboard(Context context) {
        this(context, null, 0);
    }

    public DCSSKeyboard(Context context, AttributeSet attrs) {
        this(context, attrs, 0);
    }

    public DCSSKeyboard(Context context, AttributeSet attrs, int defStyleAttr) {
        super(context, attrs, defStyleAttr);

        // Load layout
        LayoutInflater.from(context).inflate(R.layout.keyboard, this, true);

        // Keyboards
        keyboardLower = findViewById(R.id.keyboard_lower);
        keyboardUpper = findViewById(R.id.keyboard_upper);
        keyboardCtrl = findViewById(R.id.keyboard_ctrl);
        keyboardNumeric = findViewById(R.id.keyboard_numeric);
        keyboardMobile = findViewById(R.id.keyboard_mobile);
        compactToggle = findViewById(R.id.key_compact_lower);

        // Initialize key buttons - lower keyboard
        initKey(R.id.key_q);
        initKey(R.id.key_w);
        initKey(R.id.key_e);
        initKey(R.id.key_r);
        initKey(R.id.key_t);
        initKey(R.id.key_y);
        initKey(R.id.key_u);
        initKey(R.id.key_i);
        initKey(R.id.key_o);
        initKey(R.id.key_p);

        initKey(R.id.key_a);
        initKey(R.id.key_s);
        initKey(R.id.key_d);
        initKey(R.id.key_f);
        initKey(R.id.key_g);
        initKey(R.id.key_h);
        initKey(R.id.key_j);
        initKey(R.id.key_k);
        initKey(R.id.key_l);
        initKey(R.id.key_bspace);

        initKey(R.id.key_tab_lower);
        initKey(R.id.key_z);
        initKey(R.id.key_x);
        initKey(R.id.key_c);
        initKey(R.id.key_v);
        initKey(R.id.key_b);
        initKey(R.id.key_n);
        initKey(R.id.key_m);
        initKey(R.id.key_semicol);
        initKey(R.id.key_apos);

        initKey(R.id.key_shift_lower);
        initKey(R.id.key_ctrl_lower);
        initKey(R.id.key_grave);
        initKey(R.id.key_5);
        initKey(R.id.key_minus);
        initKey(R.id.key_plus);
        initKey(R.id.key_enter);
        initKey(R.id.key_compact_lower);
        initKey(R.id.key_system_keyboard);
        initKey(R.id.key_123_lower);

        // Initialize buttons - upper keyboard
        initKey(R.id.key_Q);
        initKey(R.id.key_W);
        initKey(R.id.key_E);
        initKey(R.id.key_R);
        initKey(R.id.key_T);
        initKey(R.id.key_Y);
        initKey(R.id.key_U);
        initKey(R.id.key_I);
        initKey(R.id.key_O);
        initKey(R.id.key_P);

        initKey(R.id.key_A);
        initKey(R.id.key_S);
        initKey(R.id.key_D);
        initKey(R.id.key_F);
        initKey(R.id.key_G);
        initKey(R.id.key_H);
        initKey(R.id.key_J);
        initKey(R.id.key_K);
        initKey(R.id.key_L);
        initKey(R.id.key_equal);

        initKey(R.id.key_tab_upper);
        initKey(R.id.key_Z);
        initKey(R.id.key_X);
        initKey(R.id.key_C);
        initKey(R.id.key_V);
        initKey(R.id.key_B);
        initKey(R.id.key_N);
        initKey(R.id.key_M);
        initKey(R.id.key_colon);
        initKey(R.id.key_quot);

        initKey(R.id.key_shift_upper);
        initKey(R.id.key_ctrl_upper);
        initKey(R.id.key_lt);
        initKey(R.id.key_gt);
        initKey(R.id.key_comma);
        initKey(R.id.key_dot);
        initKey(R.id.key_space);
        initKey(R.id.key_123_upper);

        // Initialize buttons - ctrl keyboard
        initKey(R.id.key_Cq);
        initKey(R.id.key_Cw);
        initKey(R.id.key_Ce);
        initKey(R.id.key_Cr);
        initKey(R.id.key_Ct);
        initKey(R.id.key_Cy);
        initKey(R.id.key_Cu);
        initKey(R.id.key_Ci);
        initKey(R.id.key_Co);
        initKey(R.id.key_Cp);

        initKey(R.id.key_Ca);
        initKey(R.id.key_Cs);
        initKey(R.id.key_Cd);
        initKey(R.id.key_Cf);
        initKey(R.id.key_Cg);
        initKey(R.id.key_Ch);
        initKey(R.id.key_Cj);
        initKey(R.id.key_Ck);
        initKey(R.id.key_Cl);
        initKey(R.id.key_pipe);

        initKey(R.id.key_quest);
        initKey(R.id.key_Cz);
        initKey(R.id.key_Cx);
        initKey(R.id.key_Cc);
        initKey(R.id.key_Cv);
        initKey(R.id.key_Cb);
        initKey(R.id.key_Cn);
        initKey(R.id.key_Cm);
        initKey(R.id.key_slash);
        initKey(R.id.key_bslash);

        initKey(R.id.key_shift_ctrl);
        initKey(R.id.key_ctrl_ctrl);
        initKey(R.id.key_lcurly);
        initKey(R.id.key_rcurly);
        initKey(R.id.key_lbracket);
        initKey(R.id.key_rbracket);
        initKey(R.id.key_escape);
        initKey(R.id.key_123_ctrl);

        // Initialize buttons - numeric keyboard
        initKey(R.id.key_num_F1);
        initKey(R.id.key_num_F2);
        initKey(R.id.key_num_F3);
        initKey(R.id.key_num_tilde);
        initKey(R.id.key_num_exclam);
        initKey(R.id.key_num_at);
        initKey(R.id.key_num_hash);
        initKey(R.id.key_num_7);
        initKey(R.id.key_num_8);
        initKey(R.id.key_num_9);

        initKey(R.id.key_num_F4);
        initKey(R.id.key_num_F5);
        initKey(R.id.key_num_F6);
        initKey(R.id.key_num_dollar);
        initKey(R.id.key_num_percent);
        initKey(R.id.key_num_circum);
        initKey(R.id.key_num_amper);
        initKey(R.id.key_num_4);
        initKey(R.id.key_num_5);
        initKey(R.id.key_num_6);

        initKey(R.id.key_num_F7);
        initKey(R.id.key_num_F8);
        initKey(R.id.key_num_F9);
        initKey(R.id.key_num_aster);
        initKey(R.id.key_num_lparen);
        initKey(R.id.key_num_rparen);
        initKey(R.id.key_num_lowline);
        initKey(R.id.key_num_1);
        initKey(R.id.key_num_2);
        initKey(R.id.key_num_3);

        initKey(R.id.key_num_F10);
        initKey(R.id.key_num_F11);
        initKey(R.id.key_num_F12);
        initKey(R.id.key_num_lt);
        initKey(R.id.key_num_gt);
        initKey(R.id.key_num_equal);
        initKey(R.id.key_num_quest);
        initKey(R.id.key_num_0);
        initKey(R.id.key_num_dot);
        initKey(R.id.key_num_enter);
        initKey(R.id.key_abc);

        // Initialize buttons - mobile compact keyboard
        initKey(R.id.key_mobile_7);
        initKey(R.id.key_mobile_8);
        initKey(R.id.key_mobile_9);
        initKey(R.id.key_mobile_explore);
        initKey(R.id.key_mobile_autofight);
        initKey(R.id.key_mobile_4);
        initKey(R.id.key_mobile_5);
        initKey(R.id.key_mobile_6);
        initKey(R.id.key_mobile_inventory);
        initKey(R.id.key_mobile_pickup);
        initKey(R.id.key_mobile_autofire);
        initKey(R.id.key_mobile_1);
        initKey(R.id.key_mobile_2);
        initKey(R.id.key_mobile_3);
        initKey(R.id.key_mobile_menu);
        initKey(R.id.key_mobile_back);
        initKey(R.id.key_mobile_expand);
        findViewById(R.id.key_mobile_expand).setOnLongClickListener(v -> {
            if (!usingWings() || !window.expandKey(true, this::openFull)) return false;
            cancelTouches();
            if (geometryChanged != null) geometryChanged.run();
            return true; // Consume the hold so release cannot open the full layout.
        });
        for (Button button : buttonList) {
            fixedLabels.put(button, button.getText());
        }
        int[] slots = {R.id.key_context_0, R.id.key_context_1, R.id.key_context_2,
                R.id.key_context_3, R.id.key_context_4, R.id.key_context_5};
        for (int i = 0; i < slots.length; ++i) {
            Button button = findViewById(slots[i]);
            contextButtons[i] = button;
            buttonList.add(button);
        }
        int index = 0;
        for (int i = 0; i < portraitRows.length; ++i) {
            portraitRows[i] = (LinearLayout) ((LinearLayout) keyboardMobile).getChildAt(i);
            for (int j = 0; j < portraitRows[i].getChildCount(); ++j) {
                Button button = (Button) portraitRows[i].getChildAt(j);
                mobileKeys[index] = button;
                portraitWeights[index++] = ((LinearLayout.LayoutParams) button.getLayoutParams()).weight;
            }
        }
        portraitStyles.put(findViewById(R.id.key_mobile_pickup), STYLE_BRONZE);
        portraitStyles.put(findViewById(R.id.key_mobile_expand), STYLE_MAGIC);
        portraitStyles.put(findViewById(R.id.key_mobile_explore), STYLE_EXPLORE);
        contextRows = findViewById(R.id.keyboard_context_rows);
        initAutofightRepeat();
    }

    // Auto-fight and auto-fire are the compact actions a player repeats many
    // times in a row, so let a long press hold either down instead of tapping
    // per attack.
    private void initAutofightRepeat() {
        initRepeatButton(R.id.key_mobile_autofight);
        initRepeatButton(R.id.key_mobile_autofire);
    }

    interface RepeatScheduler {
        void schedule(long delayMs, Runnable task);
        void cancel();
    }

    interface RepeatAction<T> {
        void fire(T button);
    }

    static final class RepeatController<T> {
        private final RepeatScheduler scheduler;
        private T owner;
        private int repeats;
        private boolean scheduled;

        RepeatController(RepeatScheduler scheduler) {
            this.scheduler = scheduler;
        }

        void start(T button, RepeatAction<T> action) {
            cancel();
            owner = button;
            repeats = 0;
            tick(action);
        }

        private void tick(RepeatAction<T> action) {
            scheduled = false;
            T button = owner;
            if (button == null) {
                return;
            }
            action.fire(button);
            if (owner != button) {
                return;
            }
            long delay = autofightRepeatDelayMs(++repeats);
            if (delay >= 0) {
                scheduled = true;
                scheduler.schedule(delay, () -> tick(action));
            } else {
                owner = null;
            }
        }

        boolean onRelease(Object releasingView) {
            if (owner != null && owner == releasingView) {
                cancel();
                return true;
            }
            return false;
        }

        void cancel() {
            owner = null;
            scheduled = false;
            scheduler.cancel();
        }

        T owner() {
            return owner;
        }

        boolean isScheduled() {
            return scheduled;
        }
    }

    @SuppressLint("ClickableViewAccessibility")
    private void initRepeatButton(int id) {
        Button button = findViewById(id);
        button.setOnLongClickListener(v -> {
            v.performHapticFeedback(HapticFeedbackConstants.LONG_PRESS);
            autofightRepeat.start(button, this::onClick);
            return true;
        });
        // Returning false leaves the click and long-click handling intact;
        // only the view that owns the active repeat ends it on release.
        button.setOnTouchListener((v, event) -> {
            int action = event.getActionMasked();
            if (action == MotionEvent.ACTION_UP || action == MotionEvent.ACTION_CANCEL) {
                autofightRepeat.onRelease(v);
            }
            return false;
        });
    }

    // Delay before the repeat that follows `repeatsSoFar` sent keys, or -1
    // once the hold has produced enough of them.
    static long autofightRepeatDelayMs(int repeatsSoFar) {
        return repeatsSoFar < AUTOFIGHT_MAX_REPEATS ? AUTOFIGHT_REPEAT_INTERVAL_MS : -1;
    }

    private void stopAutofightRepeat() {
        autofightRepeat.cancel();
    }

    Button activeRepeatingButton() {
        return autofightRepeat.owner();
    }

    boolean hasPendingAutofightRepeat() {
        return autofightRepeat.isScheduled() && autofightHandler.hasMessages(0);
    }

    @Override
    protected void onDetachedFromWindow() {
        stopAutofightRepeat();
        super.onDetachedFromWindow();
    }

    // Extra init settings
    @Override
    public void initKeyboard(int keyboardOption, int size) {
        keyboardMode = keyboardOption;
        transparentMode = false;
        // The touch-first layout is the primary Android control surface, so
        // keep every target at least 48dp even when an older installation has
        // a smaller keyboard-size preference saved.
        int minimumTouchTarget = Math.round(
                MINIMUM_TOUCH_TARGET_DP * getResources().getDisplayMetrics().density);
        int effectiveSize = Math.max(size, minimumTouchTarget);
        requestedKeyHeight = effectiveSize;
        window.configuredWidth = -1;
        super.initKeyboard(keyboardOption, effectiveSize);
        // Initial reserve; onMeasure fits every layout to the configured width
        // and font metrics before the Activity observes the keyboard height.
        findViewById(R.id.main_layout).getLayoutParams().height = 4 * effectiveSize;
        if (keyboardOption == 2) {
            transparentKeyboard();
        } else if (keyboardOption == 4) {
            keyboardLower.setVisibility(View.GONE);
            keyboardUpper.setVisibility(View.GONE);
            keyboardCtrl.setVisibility(View.GONE);
            keyboardNumeric.setVisibility(View.GONE);
            keyboardMobile.setVisibility(View.VISIBLE);
            // RelativeLayout may keep the first inflated keyboard above later
            // siblings for touch dispatch even though the compact keyboard is
            // drawn last. Make the visible surface the actual hit-test front.
            keyboardMobile.bringToFront();
            compactToggle.setVisibility(View.VISIBLE);
        }
        if (keyboardOption == 1 || keyboardOption == 2) {
            compactToggle.setVisibility(View.VISIBLE);
        }
        updateTextToolbar();
    }

    @Override
    public void refreshTextSizes() {
        window.configuredWidth = -1;
        super.refreshTextSizes();
    }

    public static boolean isTextContext(int context) {
        return context == CONTEXT_TEXT || context == CONTEXT_NUMBER;
    }

    public void setSystemKeyboardAction(Runnable action) {
        systemKeyboardAction = action;
    }

    private void requestSystemKeyboard() {
        if (isTextContext(inputContext) && systemKeyboardAction != null) {
            systemKeyboardAction.run();
        }
    }

    private View selectedLayout() {
        for (View layout : new View[] {keyboardLower, keyboardUpper, keyboardCtrl,
                keyboardNumeric, keyboardMobile}) {
            if (layout.getVisibility() == View.VISIBLE) return layout;
        }
        return keyboardLower;
    }

    private View textLayout(int context) {
        return context == CONTEXT_NUMBER ? keyboardNumeric : keyboardLower;
    }

    private void showLayout(View selected) {
        for (View layout : new View[] {keyboardLower, keyboardUpper, keyboardCtrl,
                keyboardNumeric, keyboardMobile}) {
            layout.setVisibility(layout == selected ? View.VISIBLE : View.GONE);
        }
        selected.bringToFront();
        updateTextToolbar();
    }

    static int toolbarVisibility(boolean landscape, int context) {
        if (isTextContext(context)) return View.VISIBLE;
        return landscape ? View.GONE : View.INVISIBLE;
    }

    private void updateTextToolbar() {
        if (window.landscape && usingWings() != (leftPanel != null)) {
            cancelTouches();
            window.configuredWidth = -1;
            requestLayout();
        }
        findViewById(R.id.full_layout_container).setVisibility(
                keyboardMobile.getVisibility() == View.VISIBLE ? View.GONE : View.VISIBLE);
        View toolbar = findViewById(R.id.key_system_keyboard);
        int visibility = toolbarVisibility(window.landscape, inputContext);
        if (toolbar.getVisibility() != visibility) {
            if (toolbar.getVisibility() == View.GONE || visibility == View.GONE) {
                window.configuredWidth = -1;
                requestLayout();
            }
            toolbar.setVisibility(visibility);
        }
    }

    @Override
    protected void onMeasure(int widthMeasureSpec, int heightMeasureSpec) {
        int width = MeasureSpec.getSize(widthMeasureSpec);
        if (requestedKeyHeight > 0 && width > 0 && width != window.configuredWidth) {
            if (leftPanel != null) restorePortraitRows();
            fitKeyRows(width);
            if (geometryChanged != null) post(geometryChanged);
            window.configuredWidth = width;
        }
        super.onMeasure(widthMeasureSpec, heightMeasureSpec);
    }

    // Use TextView's real line breaking, font fallback and padding rather than
    // estimating a height from sp. A fixed width with an unrestricted height
    // measures every line even when the previous configuration used short keys.
    private int measuredLines;

    private int labelHeight(Button button, CharSequence label, int width) {
        CharSequence previous = button.getText();
        button.setText(label);
        button.measure(MeasureSpec.makeMeasureSpec(width, MeasureSpec.EXACTLY),
                MeasureSpec.makeMeasureSpec(0, MeasureSpec.UNSPECIFIED));
        int height = button.getMeasuredHeight();
        measuredLines = button.getLineCount();
        button.setText(previous);
        return height;
    }

    private int fixedRowHeight(LinearLayout row, int width) {
        row.measure(MeasureSpec.makeMeasureSpec(width, MeasureSpec.EXACTLY),
                MeasureSpec.makeMeasureSpec(0, MeasureSpec.UNSPECIFIED));
        int height = requestedKeyHeight;
        for (int i = 0; i < row.getChildCount(); ++i) {
            Button button = (Button) row.getChildAt(i);
            // Read the original label: retargeting Explore to OK must not
            // change geometry when entering a menu or targeting screen.
            height = Math.max(height, labelHeight(button, fixedLabels.get(button),
                    button.getMeasuredWidth()));
        }
        return height;
    }

    private Set<Integer> contextLabelResources() {
        Set<Integer> resources = new HashSet<>();
        // Exercise the existing label mapping over ui::InputScreen and its
        // printable/action keys, so all supported pages share one reserve.
        for (int screen = 0; screen <= 19; ++screen) {
            for (int slot = 0; slot < contextButtons.length; ++slot) {
                for (int key = 9; key <= 126; ++key) {
                    int resource = contextLabelResource(screen, slot, key);
                    if (resource != 0) resources.add(resource);
                }
            }
        }
        resources.add(R.string.keyboard_more);
        resources.add(R.string.cancel);
        resources.add(R.string.keyboard_system);
        resources.add(R.string.keyboard_skip_messages);
        return resources;
    }

    private int contextRowHeight(Set<Integer> resources, int width, int fullWidth) {
        int height = requestedKeyHeight;
        for (int resource : resources) {
            // MORE has only Continue and Skip; Skip occupies two thirds of
            // the existing row rather than stretching every game's key row.
            int labelWidth = resource == R.string.keyboard_skip_messages
                    ? 2 * fullWidth / 3 : width;
            height = Math.max(height, labelHeight(contextButtons[0],
                    getResources().getString(resource), labelWidth));
        }
        return height;
    }

    private static void move(View child, LinearLayout parent) {
        ((ViewGroup) child.getParent()).removeView(child);
        parent.addView(child);
    }

    static float compactWeight(boolean wings, float portraitWeight) {
        return wings ? 1f : portraitWeight;
    }

    private void moveFixedKey(int index, LinearLayout row, boolean wings) {
        Button key = mobileKeys[index];
        ((ViewGroup) key.getParent()).removeView(key);
        row.addView(key, new LinearLayout.LayoutParams(0, LayoutParams.MATCH_PARENT,
                compactWeight(wings, portraitWeights[index])));
    }

    private void restorePortraitRows() {
        LinearLayout mobile = (LinearLayout) keyboardMobile;
        mobile.removeAllViews();
        mobile.setPadding(0, 0, 0, 0);
        mobile.setOrientation(LinearLayout.VERTICAL);
        mobile.setLayoutDirection(LAYOUT_DIRECTION_INHERIT);
        int index = 0;
        for (int i = 0; i < portraitRows.length; i++) {
            mobile.addView(portraitRows[i]);
            for (int j = 0; j < (i == 0 ? 5 : 6); j++)
                moveFixedKey(index++, portraitRows[i], false);
        }
        move(contextRows, mobile);
        directSlots = 6;
        leftPanel = rightPanel = null;
        super.refreshTextSizes();
        for (Button button : mobileKeys) {
            if (isWingCombatKey(button.getId()))
                button.setText(fixedLabels.get(button));
        }
        for (Button button : contextButtons) updateContextLabel(button);
        refreshCompactStyles();
        if (!transparentMode) findViewById(R.id.main_layout).setBackgroundResource(
                R.drawable.kb_panel_bg);
    }

    private LinearLayout panel(int width) {
        LinearLayout panel = new LinearLayout(getContext());
        panel.setOrientation(LinearLayout.VERTICAL);
        panel.setClickable(true); // Empty positions must not click the dungeon.
        if (!transparentMode) panel.setBackgroundResource(R.drawable.kb_panel_bg);
        ((LinearLayout) keyboardMobile).addView(panel, width, LayoutParams.WRAP_CONTENT);
        return panel;
    }

    @Override
    protected void onLayout(boolean changed, int l, int t, int r, int b) {
        super.onLayout(changed, l, t, r, b);
        if (android.os.Build.VERSION.SDK_INT < 29) return;
        java.util.List<android.graphics.Rect> exclusions = new java.util.ArrayList<>();
        android.view.WindowInsets insets = getRootWindowInsets();
        if (usingWings() && insets != null) {
            android.graphics.Insets gestures = insets.getSystemGestureInsets();
            int[] location = new int[2];
            getLocationInWindow(location);
            int left = gestures.left - location[0];
            int right = getRootView().getWidth() - gestures.right - location[0];
            for (Button key : buttonList) {
                if (!key.isShown() || !key.isEnabled()) continue;
                android.graphics.Rect rect = new android.graphics.Rect();
                key.getDrawingRect(rect);
                offsetDescendantRectToMyCoords(key, rect);
                if (rect.left < left || rect.right > right) exclusions.add(rect);
            }
        }
        setSystemGestureExclusionRects(exclusions);
    }

    static int wingRowHeight(int requested, int measured, int available) {
        // Four equal rows. Only compromise the touch target when the whole
        // safe area is shorter than four keys.
        int preferred = Math.max(requested, measured);
        return available > 0 ? Math.min(preferred, Math.max(1, available / 4)) : preferred;
    }

    static int wingWidth(int width, int height, int edges, float density) {
        // Round one cell first so every three-column row has identical edges.
        int cell = Math.max(Math.round(52 * density), Math.min(Math.round(60 * density), width / 14));
        if (width >= 840 * density && height >= 540 * density) {
            // Expand only into space beyond the compact wings and 640dp viewport.
            int budget = (width - edges - (int) Math.ceil(640 * density)) / 6;
            int preferred = Math.min(Math.round(80 * density), width / 16);
            cell = Math.max(cell, Math.min(preferred, budget));
        }
        return 3 * cell;
    }

    private static boolean isWingCombatKey(int id) {
        return id == R.id.key_mobile_autofight || id == R.id.key_mobile_autofire;
    }

    static String formatBalancedButtonLabel(int id, String text, float measured, int available) {
        // Keep the two combat labels paired even when all four characters fit.
        if (!isWingCombatKey(id) && measured <= available) return text;
        if (text.codePointCount(0, text.length()) != 4) return text;
        for (int i = 0; i < text.length();) {
            int code = text.codePointAt(i);
            if (!Character.isIdeographic(code)) return text;
            i += Character.charCount(code);
        }
        int middle = text.offsetByCodePoints(0, 2);
        return text.substring(0, middle) + "\n" + text.substring(middle);
    }

    private static String wingLabel(Button button, String label, int width) {
        int available = width - button.getCompoundPaddingLeft() - button.getCompoundPaddingRight();
        return formatBalancedButtonLabel(button.getId(), label,
                button.getPaint().measureText(label), available);
    }

    private void sizeWingKey(Button key, boolean icon) {
        key.setTextSize(icon ? 18 : 13);
        // The stone drawable has a 1.5dp inset on each edge.
        int padding = dp(2);
        key.setPadding(padding, padding, padding, padding);
    }

    private void fitWings(int width) {
        LinearLayout mobile = (LinearLayout) keyboardMobile;
        mobile.removeAllViews();
        mobile.setOrientation(LinearLayout.HORIZONTAL);
        mobile.setPadding(window.leftEdge, 0, window.rightEdge, 0);
        mobile.setLayoutDirection(LAYOUT_DIRECTION_LTR);
        findViewById(R.id.main_layout).setBackgroundColor(Color.TRANSPARENT);
        int availableHeight = Math.max(1, window.height - dp(48));
        wingWidth = wingWidth(width, window.height, window.leftEdge + window.rightEdge,
                getResources().getDisplayMetrics().density);
        leftPanel = panel(wingWidth);
        mobile.addView(new View(getContext()), new LinearLayout.LayoutParams(0, 1, 1));
        rightPanel = panel(wingWidth);
        refreshCompactStyles();

        int height = Math.max(requestedKeyHeight, wingWidth / 3);
        for (int side = 0; side < 2; ++side) {
            LinearLayout parent = side == 0 ? leftPanel : rightPanel;
            for (int row = 0; row < (side == 0 ? LEFT_ROW_STARTS.length : RIGHT_ROWS.length); ++row) {
                LinearLayout keys = new LinearLayout(getContext());
                keys.setBaselineAligned(false);
                parent.addView(keys, LayoutParams.MATCH_PARENT, LayoutParams.WRAP_CONTENT);
                int columns = side == 0 ? 3 : RIGHT_ROWS[row].length;
                for (int col = 0; col < columns; ++col) {
                    int index = wingKeyIndex(side, row, col);
                    Button key = mobileKeys[index];
                    moveFixedKey(index, keys, true);
                    sizeWingKey(key, side == 0 && key.getId() != R.id.key_mobile_5);
                    int w = wingWidth / columns;
                    String label = wingLabel(key, fixedLabels.get(key).toString(), w);
                    if (isWingCombatKey(key.getId())) key.setText(label);
                    if (key.getId() == R.id.key_mobile_explore) {
                        height = Math.max(height, labelHeight(key,
                                getResources().getString(R.string.ok), w));
                    }
                    height = Math.max(height, labelHeight(key, label, w));
                }
            }
        }
        rightPanel.addView(contextRows);
        for (Button button : contextButtons) sizeWingKey(button, false);
        // Measure the unprojected resource set. Measuring only the visible
        // subset would oscillate when the longest action moves into More.
        Set<Integer> resources = contextLabelResources();
        int lines = 0;
        Button probe = contextButtons[0];
        for (int resource : resources) {
            if (resource == R.string.keyboard_skip_messages) continue;
            labelHeight(probe, getResources().getString(resource), wingWidth / 3);
            lines = Math.max(lines, measuredLines);
        }
        int columns = wingColumns(lines);
        directSlots = columns * 2;
        LinearLayout first = findViewById(R.id.keyboard_context_first);
        LinearLayout second = findViewById(R.id.keyboard_context_second);
        LinearLayout unused = new LinearLayout(getContext());
        unused.setVisibility(GONE);
        mobile.addView(unused);
        for (int i = 0; i < contextButtons.length; ++i) {
            move(contextButtons[i], i >= directSlots ? unused : i < columns ? first : second);
            contextButtons[i].getLayoutParams().height = LayoutParams.MATCH_PARENT;
            updateContextLabel(contextButtons[i]);
        }
        for (int resource : resources) {
            int w = resource == R.string.keyboard_skip_messages
                    ? 2 * wingWidth / 3 : wingWidth / columns;
            height = Math.max(height, labelHeight(probe, getResources().getString(resource), w));
        }
        height = wingRowHeight(requestedKeyHeight, height, availableHeight);
        for (int i = 0; i < 4; ++i) leftPanel.getChildAt(i).getLayoutParams().height = height;
        for (int i = 0; i < 2; ++i) rightPanel.getChildAt(i).getLayoutParams().height = height;
        second.setVisibility(VISIBLE);
        first.getLayoutParams().height = second.getLayoutParams().height = height;
        contextRows.getLayoutParams().height = 2 * height;
        findViewById(R.id.main_layout).getLayoutParams().height = 4 * height;
    }

    private void fitKeyRows(int width) {
        // XML's zero padding bypasses the AppCompat shape's transparent
        // insets. Reserve those insets explicitly so letters never spill off
        // the coloured key face. Do not use its additional default content
        // padding: the ten-column full keyboard needs the remaining width.
        int horizontalInset = getResources().getDimensionPixelSize(
                androidx.appcompat.R.dimen.abc_button_inset_horizontal_material);
        int verticalInset = getResources().getDimensionPixelSize(
                androidx.appcompat.R.dimen.abc_button_inset_vertical_material);
        for (Button button : buttonList) {
            button.setPadding(horizontalInset, verticalInset, horizontalInset, verticalInset);
        }
        if (usingWings()) {
            fitWings(width);
            return;
        }
        LinearLayout[] layouts = {(LinearLayout) keyboardLower,
                (LinearLayout) keyboardUpper, (LinearLayout) keyboardCtrl,
                (LinearLayout) keyboardNumeric, (LinearLayout) keyboardMobile};
        int[][] heights = new int[layouts.length][4];
        for (int i = 0; i < layouts.length; ++i) {
            LinearLayout layout = layouts[i];
            int rows = layout == keyboardMobile ? 3 : 4;
            for (int row = 0; row < rows; ++row) {
                heights[i][row] = fixedRowHeight((LinearLayout) layout.getChildAt(row), width);
            }
        }
        // Explore is also the persistent confirm key outside GAME.
        Button explore = findViewById(R.id.key_mobile_explore);
        int[] mobileHeights = heights[layouts.length - 1];
        mobileHeights[0] = Math.max(mobileHeights[0], labelHeight(explore,
                getResources().getString(R.string.ok), explore.getMeasuredWidth()));

        Set<Integer> resources = contextLabelResources();
        int contextHeight = contextRowHeight(resources, width / 6, width);
        int twoLines = labelHeight(contextButtons[0], "M\nM", width / 6);
        int columns = contextHeight > Math.max(requestedKeyHeight, twoLines) ? 3 : 6;
        if (columns == 3) {
            contextHeight = contextRowHeight(resources, width / 3, width);
        }
        LinearLayout first = findViewById(R.id.keyboard_context_first);
        LinearLayout second = findViewById(R.id.keyboard_context_second);
        for (int i = 0; i < contextButtons.length; ++i) {
            Button button = contextButtons[i];
            LinearLayout destination = i < columns ? first : second;
            if (button.getParent() != destination) {
                ((ViewGroup) button.getParent()).removeView(button);
                destination.addView(button);
            }
        }
        second.setVisibility(columns == 3 ? View.VISIBLE : View.GONE);
        int rowLimit = window.dockRowLimit(getResources().getDisplayMetrics().density, inputContext);
        contextHeight = Math.min(contextHeight, rowLimit);
        int contextRows = contextButtons.length / columns;
        mobileHeights[3] = contextRows * contextHeight;
        first.getLayoutParams().height = contextHeight;
        second.getLayoutParams().height = contextHeight;
        for (Button button : contextButtons) {
            button.getLayoutParams().height = ViewGroup.LayoutParams.MATCH_PARENT;
        }
        int fullHeight = 0;
        int mobileHeight = 0;
        for (int i = 0; i < layouts.length; ++i) {
            LinearLayout layout = layouts[i];
            int rows = layout == keyboardMobile ? 3 : 4;
            for (int row = 0; row < rows; ++row) {
                heights[i][row] = Math.min(heights[i][row], rowLimit);
                LinearLayout keyRow = (LinearLayout) layout.getChildAt(row);
                for (int key = 0; key < keyRow.getChildCount(); ++key) {
                    keyRow.getChildAt(key).getLayoutParams().height = heights[i][row];
                }
            }
            int height = heights[i][0] + heights[i][1] + heights[i][2] + heights[i][3];
            if (layout == keyboardMobile) mobileHeight = height;
            else fullHeight = Math.max(fullHeight, height);
        }
        Button systemKeyboard = findViewById(R.id.key_system_keyboard);
        int toolbarHeight = systemKeyboard.getVisibility() == View.GONE ? 0
                : Math.max(requestedKeyHeight,
                labelHeight(systemKeyboard, fixedLabels.get(systemKeyboard), width));
        toolbarHeight = Math.min(toolbarHeight, rowLimit);
        systemKeyboard.getLayoutParams().height = toolbarHeight;
        findViewById(R.id.full_keys_layout).getLayoutParams().height = fullHeight;
        findViewById(R.id.keyboard_context_rows).getLayoutParams().height = mobileHeights[3];
        if (window.landscape) {
            findViewById(R.id.main_layout).getLayoutParams().height = fullHeight + toolbarHeight;
            return;
        }
        // Keep the native surface stable, without combining the tallest row
        // from each different layout into an unnecessarily large keyboard.
        findViewById(R.id.main_layout).getLayoutParams().height =
                Math.max(mobileHeight, fullHeight + toolbarHeight);
    }

    // Called on the Android UI thread. Repeated native input waits must not
    // override a user's manual choice of full/compact/numeric layout.
    // Screen values match ui::InputScreen. No translated text is an identity.
    // Slot-based tables come first; pages whose slots hold different keys per
    // situation resolve by the game key instead.
    public static int contextLabelResource(int screen, int slot, int key) {
        if (key == KEY_MORE) return R.string.keyboard_more;
        switch (screen) {
            case 1: // Inventory (including pickup)
                if (key == '-') return R.string.keyboard_known_toggle;
                switch (slot) {
                    case 0: return R.string.ok;
                    case 1: return R.string.back;
                    case 2: return R.string.keyboard_previous_category;
                    case 3: return R.string.keyboard_next_category;
                    case 5: return R.string.keyboard_switch_action;
                }
                break;
            case 2: // Item description
            case 3: // Spell description
                if (slot == 1) return R.string.back;
                break;
            case 4: // Targeting
                switch (slot) {
                    case 0: return R.string.ok;
                    case 1: return R.string.cancel;
                    case 2: return R.string.keyboard_previous_target;
                    case 3: return R.string.keyboard_next_target;
                    case 4: return R.string.keyboard_self;
                }
                break;
            case 5: // Confirmation
                if (slot == 2) return R.string.keyboard_always;
                break;
            case 7: // Level map
                switch (slot) {
                    case 1: return R.string.back;
                    case 2: return R.string.keyboard_upstairs;
                    case 3: return R.string.keyboard_downstairs;
                    case 4: return R.string.keyboard_portals;
                    case 5: return R.string.keyboard_traps;
                }
                break;
            case 8: // Use-item menus (wield, wear, quaff, read, evoke, ...)
                switch (key) {
                    case '!': return R.string.keyboard_switch_action;
                    case '?': return R.string.keyboard_describe;
                    case ',': return R.string.keyboard_switch_list;
                    case '-': return R.string.keyboard_unarmed;
                }
                break;
            case 9: // Shop
                switch (key) {
                    case '!': return R.string.keyboard_switch_action;
                    case '/': return R.string.keyboard_sort;
                    case '$': return R.string.keyboard_shopping_list;
                }
                break;
            case 10: // Generic menus with a mode cycle, help or sorting
                switch (key) {
                    case '/': return R.string.keyboard_sort;
                    case '=': return R.string.keyboard_filter_useless;
                    case '-': return R.string.keyboard_more_info;
                }
                break;
            case 11: // Monster and generic descriptions
            case 12: // God description and join
                switch (key) {
                    case '!': return R.string.keyboard_cycle_pane;
                    case 13: return R.string.keyboard_join;
                }
                break;
            case 13: // Feature description
                switch (key) {
                    case '<': return R.string.keyboard_go_up;
                    case '>': return R.string.keyboard_go_down;
                    case '[':
                    case ']': return R.string.keyboard_view_destination;
                    case 'o': return R.string.keyboard_open_door;
                    case 'c': return R.string.keyboard_close_door;
                }
                break;
            case 14: // Skills
                switch (key) {
                    case '=': return R.string.keyboard_set_target;
                    case '-': return R.string.keyboard_clear_target;
                    case '!': return R.string.keyboard_cycle_view;
                    case '*': return R.string.keyboard_all_skills;
                }
                break;
            case 15: // Interlevel travel prompt
                switch (key) {
                    case 9: return R.string.keyboard_default_target;
                    case '*': return R.string.keyboard_waypoints;
                    case '_': return R.string.keyboard_altars;
                }
                break;
            case 16: // Display layer toggles
                switch (key) {
                    case 'a': return R.string.keyboard_layers_all;
                    case 'm': return R.string.keyboard_layers_monsters;
                    case 'p': return R.string.keyboard_layers_player;
                    case 'i': return R.string.keyboard_layers_items;
                    case 'c': return R.string.keyboard_layers_clouds;
                }
                break;
            case 17: // Quiver action selection
                switch (key) {
                    case '*': return R.string.keyboard_inventory;
                    case '&': return R.string.keyboard_all_spells;
                    case '^': return R.string.keyboard_all_abilities;
                    case '-': return R.string.keyboard_clear_quiver;
                }
                break;
            case 18: // Ordinary dungeon commands; keys follow the live bindings
                switch (slot) {
                    case 0: return R.string.keyboard_rest;
                    case 1: return R.string.keyboard_quaff;
                    case 2: return R.string.keyboard_read;
                    case 3: return R.string.keyboard_fire;
                    case 4: return R.string.keyboard_cast;
                    case 5: return R.string.keyboard_ability;
                }
                break;
            case 19: // Shout and ally orders prompt
                switch (key) {
                    case 't': return R.string.keyboard_shout;
                    case 'a': return R.string.keyboard_order_attack;
                    case 'r': return R.string.keyboard_order_retreat;
                    case 's': return R.string.keyboard_order_stop;
                    case 'g': return R.string.keyboard_order_guard;
                    case 'f': return R.string.keyboard_order_follow;
                }
                break;
        }
        switch (key) {
            case KEY_MORE: return R.string.keyboard_more;
            case 13: return R.string.ok;
            case 27: return R.string.back;
            case '!': return R.string.keyboard_cycle_mode;
            case '?': return R.string.keyboard_help;
        }
        return 0;
    }

    // Semantic colour group for a context-row button. Pure helper so JVM tests
    // can cover every screen/slot/key classification without Android inflation.
    static int semanticGroupForContextKey(int screen, int slot, int key) {
        if (key == INPUT_MORE_KEY) {
            return STYLE_MAGIC;
        }
        switch (screen) {
            case 18: // Ordinary dungeon commands (GAME)
                switch (slot) {
                    case 0: // Rest
                    case 1: // Quaff
                    case 2: // Read
                        return STYLE_BRONZE;
                    case 3: // Fire
                        return STYLE_COMBAT;
                    case 4: // Cast
                    case 5: // Ability
                        return STYLE_MAGIC;
                }
                break;
            case 4: // Targeting
                switch (slot) {
                    case 0: return STYLE_COMBAT;
                    case 1: return STYLE_NEUTRAL;
                    case 2:
                    case 3:
                    case 4:
                        return STYLE_BRONZE;
                }
                break;
            case 5: // Confirmation
                switch (slot) {
                    case 0: return STYLE_BRONZE;
                    case 1: return STYLE_NEUTRAL;
                    case 2: return STYLE_COMBAT;
                }
                break;
            case 1: // Inventory (including pickup)
                if (slot == 0) return STYLE_BRONZE;
                if (slot == 1) return STYLE_NEUTRAL;
                break;
            case 7: // Level map
                if (slot == 0 && key == 13) return STYLE_BRONZE;
                if (slot == 1 || key == 27) return STYLE_NEUTRAL;
                if (key == '<' || key == '>' || key == 9 || key == '^'
                        || (slot >= 2 && slot <= 4)) {
                    return STYLE_EXPLORE;
                }
                break;
            case 13: // Feature description
                if (slot == 0 && key == 13) return STYLE_BRONZE;
                if (slot == 1 || key == 27) return STYLE_NEUTRAL;
                if (key == '<' || key == '>' || key == '[' || key == ']') {
                    return STYLE_EXPLORE;
                }
                if (key == 'o' || key == 'c') return STYLE_BRONZE;
                break;
            case 15: // Interlevel travel prompt
                if (slot == 0 && key == 13) return STYLE_BRONZE;
                if (slot == 1 || key == 27) return STYLE_NEUTRAL;
                if (key == 9 || key == '*' || key == '_') return STYLE_EXPLORE;
                break;
            case 12: // God description and join
                if (key == 13) return STYLE_BRONZE;
                break;
            case 17: // Quiver action selection
                if (key == '&' || key == '^') return STYLE_MAGIC;
                break;
            case 19: // Shout and ally orders prompt
                if (key == 'a') return STYLE_COMBAT;
                if (key == 'r') return STYLE_EXPLORE;
                if (key != 0 && key != 27) return STYLE_BRONZE;
                break;
        }
        if (slot == 0 && key == 13) {
            return STYLE_BRONZE;
        }
        return STYLE_NEUTRAL;
    }

    static int compactStyle(boolean wings, int id, int portraitStyle) {
        if (!wings) return portraitStyle;
        if (isWingCombatKey(id)) return STYLE_COMBAT;
        if (id == R.id.key_mobile_explore
                || (id == R.id.key_mobile_5 && portraitStyle == STYLE_BRONZE))
            return STYLE_BRONZE;
        return portraitStyle == STYLE_DPAD ? STYLE_DPAD : STYLE_NEUTRAL;
    }

    private void setCompactStyle(Button button, int style) {
        // Context updates can arrive before measurement or without a rotation.
        portraitStyles.put(button, style);
        applySemanticStyle(button, style);
    }

    private void refreshCompactStyles() {
        for (Map.Entry<Button, Integer> entry : portraitStyles.entrySet())
            applySemanticStyle(entry.getKey(), entry.getValue());
    }

    private void applySemanticStyle(Button button, int style) {
        if (transparentMode || button == null) {
            return;
        }
        int backgroundRes;
        int textColorRes;
        switch (compactStyle(leftPanel != null, button.getId(), style)) {
            case STYLE_DPAD:
                backgroundRes = R.drawable.kb_btn_dpad;
                textColorRes = R.color.kb_dpad_text;
                break;
            case STYLE_EXPLORE:
                backgroundRes = R.drawable.kb_btn_explore;
                textColorRes = R.color.kb_explore_text;
                break;
            case STYLE_COMBAT:
                backgroundRes = R.drawable.kb_btn_combat;
                textColorRes = R.color.kb_combat_text;
                break;
            case STYLE_MAGIC:
                backgroundRes = R.drawable.kb_btn_magic;
                textColorRes = R.color.kb_magic_text;
                break;
            case STYLE_BRONZE:
                backgroundRes = R.drawable.kb_btn_bronze;
                textColorRes = R.color.kb_bronze_text;
                break;
            case STYLE_NEUTRAL:
            default:
                backgroundRes = R.drawable.kb_btn_neutral;
                textColorRes = R.color.kb_neutral_text;
                break;
        }
        int padLeft = button.getPaddingLeft();
        int padTop = button.getPaddingTop();
        int padRight = button.getPaddingRight();
        int padBottom = button.getPaddingBottom();
        button.setBackgroundResource(backgroundRes);
        button.setPadding(padLeft, padTop, padRight, padBottom);
        button.setTextColor(ContextCompat.getColor(getContext(), textColorRes));
    }

    // Discard a full layout selected in the startup menu only. In-game
    // prompts still restore the user's chosen keyboard on exit.
    public void prepareDungeonKeyboard() {
        if (keyboardMode != 4 || !window.landscape) return;
        manualFull = false;
        layoutBeforeText = null;
        showLayout(keyboardMobile);
    }

    public void setInputContext(int context, int screen, String[] labels, int[] keys) {
        if (keyboardMode == 0 || keyboardMode == 3) {
            return;
        }
        Log.i("AndroidKeyboard", "context=" + context + " screen=" + screen
                + " manualFull=" + manualFull + " height=" + getHeight());
        boolean text = isTextContext(context);
        boolean wasText = isTextContext(inputContext);
        boolean more = screen == 6 && keys[2] == 0 && keys[3] == 0
                && keys[4] == 0 && keys[5] == 0;
        for (int i = 0; i < contextButtons.length; ++i) {
            Button button = contextButtons[i];
            final int key = keys[i];
            String label = labels[i] == null ? "" : labels[i];
            if (key != 0 && label.isEmpty()) {
                int resource = contextLabelResource(screen, i, key);
                if (resource != 0) label = getResources().getString(resource);
            }
            boolean active = key != 0 && !label.isEmpty();
            button.setContentDescription(label);
            updateContextLabel(button);
            button.setEnabled(active);
            button.setVisibility(active ? View.VISIBLE
                    : more ? View.GONE : View.INVISIBLE);
            ((LinearLayout.LayoutParams) button.getLayoutParams()).weight = more && i == 1 ? 2 : 1;
            button.setOnClickListener(active ? v -> sendContextKey(key) : null);
            setCompactStyle(button, active
                    ? semanticGroupForContextKey(screen, i, key) : STYLE_NEUTRAL);
        }
        if (text) {
            setTextAction(contextButtons[0], R.string.ok, () -> sendContextKey(13));
            setCompactStyle(contextButtons[0], STYLE_BRONZE);
            setTextAction(contextButtons[1], R.string.cancel, () -> sendContextKey(27));
            setCompactStyle(contextButtons[1], STYLE_NEUTRAL);
            setTextAction(contextButtons[2], R.string.keyboard_system, this::requestSystemKeyboard);
            setCompactStyle(contextButtons[2], STYLE_MAGIC);
        }
        boolean gameplay = context == CONTEXT_GAME;
        if (!gameplay) {
            // A menu, prompt or targeting screen ends the allowed range for a
            // held auto-fight: further keys would answer that screen instead.
            stopAutofightRepeat();
        }
        if (context == inputContext) {
            return;
        }
        cancelTouches();
        inputContext = context;
        retarget(R.id.key_mobile_explore,
                gameplay ? KeyEvent.KEYCODE_O : KeyEvent.KEYCODE_ENTER,
                getResources().getString(gameplay ? R.string.keyboard_explore : R.string.ok));
        setCompactStyle(findViewById(R.id.key_mobile_explore),
                gameplay ? STYLE_EXPLORE : STYLE_BRONZE);
        // In the dungeon the centre of the pad waits one turn (CMD_WAIT via
        // '.'); resting lives in the action row. Every other context keeps
        // numpad 5 so menus, targeting and the level map see their usual key.
        retarget(R.id.key_mobile_5,
                gameplay ? KeyEvent.KEYCODE_PERIOD : KeyEvent.KEYCODE_NUMPAD_5,
                gameplay ? getResources().getString(R.string.keyboard_wait) : "5");
        setCompactStyle(findViewById(R.id.key_mobile_5),
                gameplay ? STYLE_BRONZE : STYLE_DPAD);
        for (int id : new int[] {R.id.key_mobile_autofight, R.id.key_mobile_autofire,
                R.id.key_mobile_inventory, R.id.key_mobile_pickup, R.id.key_mobile_menu}) {
            // Keep grid geometry stable while removing gameplay-only actions.
            findViewById(id).setVisibility(gameplay ? View.VISIBLE : View.INVISIBLE);
        }
        if (text) {
            if (!wasText) {
                layoutBeforeText = selectedLayout();
                manualFullBeforeText = manualFull;
            }
            // The entry is visible immediately even if the previous manual
            // layout was numeric, Ctrl or uppercase. Number prompts (counts,
            // skill targets) open on the digit layout, which has a decimal
            // point and Enter; "abc" still reaches the letters.
            showLayout(textLayout(context));
            return;
        }
        if (!text && wasText && layoutBeforeText != null) {
            manualFull = manualFullBeforeText;
            showLayout(layoutBeforeText);
            layoutBeforeText = null;
            return;
        }
        if (manualFull) {
            return;
        }
        keyboardUpper.setVisibility(View.GONE);
        keyboardCtrl.setVisibility(View.GONE);
        keyboardNumeric.setVisibility(View.GONE);
        boolean full = text || gameplay && keyboardMode != 4;
        keyboardLower.setVisibility(full ? View.VISIBLE : View.GONE);
        keyboardMobile.setVisibility(full ? View.GONE : View.VISIBLE);
        if (!full) {
            keyboardMobile.bringToFront();
        }
        updateTextToolbar();
    }

    @Override
    protected void sendContextKey(int key) {
        stopAutofightRepeat();
        super.sendContextKey(key);
    }

    private void updateContextLabel(Button button) {
        CharSequence label = button.getContentDescription();
        button.setText(leftPanel == null || label == null ? label
                : wingLabel(button, label.toString(), wingWidth / (directSlots / 2)));
    }

    private void setTextAction(Button button, int label, Runnable action) {
        button.setContentDescription(getResources().getString(label));
        updateContextLabel(button);
        button.setVisibility(View.VISIBLE);
        button.setEnabled(true);
        button.setOnClickListener(v -> {
            stopAutofightRepeat();
            action.run();
        });
    }

    // A fixed button whose key and label follow the input context.
    private void retarget(int id, int keycode, CharSequence label) {
        Button button = findViewById(id);
        button.setTag(Integer.toString(keycode));
        button.setText(label);
        button.setContentDescription(label);
    }

    private void openFull() {
        manualFull = true;
        keyboardMobile.setVisibility(View.GONE);
        keyboardLower.setVisibility(View.VISIBLE);
    }

    // Swap keyboards
    @Override
    protected void updateLayout(View v) {
        if (v != autofightRepeat.owner()) {
            stopAutofightRepeat();
        }
        if ("layout".equals(v.getTag())) cancelTouches();
        Log.i("AndroidKeyboard", "updateLayout key=" + v.getId()
                + " context=" + inputContext + " height=" + getHeight());
        if (v.getId() == R.id.key_system_keyboard) {
            requestSystemKeyboard();
            return;
        } else if (v.getId() == R.id.key_mobile_expand) {
            window.expandKey(false, this::openFull);
        } else if (v.getId() == R.id.key_compact_lower) {
            manualFull = false;
            keyboardLower.setVisibility(View.GONE);
            keyboardUpper.setVisibility(View.GONE);
            keyboardCtrl.setVisibility(View.GONE);
            keyboardNumeric.setVisibility(View.GONE);
            keyboardMobile.setVisibility(View.VISIBLE);
            keyboardMobile.bringToFront();
        } else if ((v.getId() == R.id.key_shift_lower) ||
                (v.getId() == R.id.key_shift_ctrl)) {
            keyboardLower.setVisibility(View.GONE);
            keyboardCtrl.setVisibility(View.GONE);
            keyboardNumeric.setVisibility(View.GONE);
            keyboardMobile.setVisibility(View.GONE);
            keyboardUpper.setVisibility(View.VISIBLE);
        } else if (v.getId() == R.id.key_ctrl_lower ||
                v.getId() == R.id.key_ctrl_upper) {
            keyboardLower.setVisibility(View.GONE);
            keyboardUpper.setVisibility(View.GONE);
            keyboardNumeric.setVisibility(View.GONE);
            keyboardMobile.setVisibility(View.GONE);
            keyboardCtrl.setVisibility(View.VISIBLE);
        } else if ((v.getId() == R.id.key_123_lower) ||
                (v.getId() == R.id.key_123_upper) ||
                (v.getId() == R.id.key_123_ctrl)) {
            keyboardLower.setVisibility(View.GONE);
            keyboardUpper.setVisibility(View.GONE);
            keyboardCtrl.setVisibility(View.GONE);
            keyboardMobile.setVisibility(View.GONE);
            keyboardNumeric.setVisibility(View.VISIBLE);
        } else if ((v.getId() == R.id.key_abc) ||
                (((LinearLayout)v.getParent().getParent()).getId() == R.id.keyboard_upper) ||
                (((LinearLayout)v.getParent().getParent()).getId() == R.id.keyboard_ctrl)) {
            keyboardUpper.setVisibility(View.GONE);
            keyboardCtrl.setVisibility(View.GONE);
            keyboardNumeric.setVisibility(View.GONE);
            keyboardMobile.setVisibility(View.GONE);
            keyboardLower.setVisibility(View.VISIBLE);
        }
        updateTextToolbar();
    }

    // Turn keyboard transparent
    private void transparentKeyboard() {
        transparentMode = true;
        RelativeLayout mainLayout = findViewById(R.id.main_layout);
        mainLayout.setBackgroundColor(Color.TRANSPARENT);
        for (Button button : buttonList) {
            button.setBackgroundResource(R.drawable.transparent_button);
        }
    }

}
