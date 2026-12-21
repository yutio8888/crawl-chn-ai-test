package org.develz.crawl;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertFalse;
import static org.junit.Assert.assertNull;
import static org.junit.Assert.assertSame;
import static org.junit.Assert.assertTrue;

import android.content.ComponentName;
import android.content.Context;
import android.content.pm.ActivityInfo;
import android.content.res.Configuration;
import android.content.res.Resources;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Rect;
import android.graphics.drawable.Drawable;
import android.text.Layout;
import android.util.TypedValue;
import android.view.ContextThemeWrapper;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.view.KeyEvent;
import android.view.inputmethod.BaseInputConnection;
import android.widget.Button;
import android.widget.LinearLayout;

import androidx.test.ext.junit.runners.AndroidJUnit4;
import androidx.test.platform.app.InstrumentationRegistry;

import org.junit.Test;
import org.junit.runner.RunWith;

import java.util.Locale;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

@RunWith(AndroidJUnit4.class)
public class DCSSKeyboardConfigurationTest {
    @Test
    public void gameHandlesFontAndNightModeWithUserOrientation() throws Exception {
        Context context = InstrumentationRegistry.getInstrumentation().getTargetContext();
        ActivityInfo info = context.getPackageManager().getActivityInfo(
                new ComponentName(context, DungeonCrawlStoneSoup.class), 0);
        assertTrue((info.configChanges & ActivityInfo.CONFIG_FONT_SCALE) != 0);
        assertTrue((info.configChanges & ActivityInfo.CONFIG_UI_MODE) != 0);
        assertEquals(ActivityInfo.SCREEN_ORIENTATION_USER, info.screenOrientation);
    }

    @Test
    public void enteringDungeonRestoresCompactWingsBeforeAnotherTouch() {
        InstrumentationRegistry.getInstrumentation().runOnMainSync(() -> {
            Context context = new ContextThemeWrapper(
                    InstrumentationRegistry.getInstrumentation().getTargetContext(), R.style.CrawlTheme);
            DCSSKeyboard keyboard = new DCSSKeyboard(context);
            keyboard.initKeyboard(4, 0);
            keyboard.setWindowGeometry(true, Math.round(854 * context.getResources().getDisplayMetrics().density),
                    Math.round(411 * context.getResources().getDisplayMetrics().density), 0, 0);
            keyboard.setInputContext(DCSSKeyboard.CONTEXT_NAVIGATION, 0, new String[6], new int[6]);
            measureKeyboard(keyboard, 854);
            keyboard.updateLayout(keyboard.findViewById(R.id.key_mobile_expand));
            keyboard.setInputContext(DCSSKeyboard.CONTEXT_TEXT, 0, new String[6], new int[6]);
            measureKeyboard(keyboard, 854);
            assertFalse(keyboard.usingWings());
            keyboard.prepareDungeonKeyboard();
            keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 18, new String[6], new int[6]);
            measureKeyboard(keyboard, 854);
            assertTrue(keyboard.usingWings());
            assertTrue(keyboard.leftOccupation() > 0 && keyboard.rightOccupation() > 0);
        });
    }

    @Test
    public void chineseWingGridBalancesBothCombatKeysAndRestoresPortrait() {
        InstrumentationRegistry.getInstrumentation().runOnMainSync(() -> {
            Context target = InstrumentationRegistry.getInstrumentation().getTargetContext();
            for (float scale : new float[]{1f, 1.3f}) {
                Configuration config = new Configuration(target.getResources().getConfiguration());
                config.setLocale(Locale.SIMPLIFIED_CHINESE);
                config.fontScale = scale;
                Context context = new ContextThemeWrapper(
                        target.createConfigurationContext(config), R.style.CrawlTheme);
                float density = context.getResources().getDisplayMetrics().density;
                DCSSKeyboard keyboard = new DCSSKeyboard(context);
                keyboard.initKeyboard(4, 0);
                int[] actions = {'5', 'q', 'r', 'f', 'z', 'a'};
                keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 18, new String[6], actions);
                measureKeyboard(keyboard, 411);
                LinearLayout mobile = keyboard.findViewById(R.id.keyboard_mobile);
                List<String> portrait = compactRows(mobile);
                Button inventory = keyboard.findViewById(R.id.key_mobile_inventory);
                Button pickup = keyboard.findViewById(R.id.key_mobile_pickup);
                Button fight = keyboard.findViewById(R.id.key_mobile_autofight);
                Button fire = keyboard.findViewById(R.id.key_mobile_autofire);
                Button explore = keyboard.findViewById(R.id.key_mobile_explore);
                Button rest = keyboard.findViewById(R.id.key_context_0);
                Button expand = keyboard.findViewById(R.id.key_mobile_expand);
                Button wait = keyboard.findViewById(R.id.key_mobile_5);
                int purple = expand.getCurrentTextColor();
                int bronze = rest.getCurrentTextColor();
                int green = explore.getCurrentTextColor();
                keyboard.setWindowGeometry(true, Math.round(854 * density),
                        Math.round(411 * density), 0, 0);
                measureKeyboard(keyboard, 854);
                keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 18, new String[6], actions);
                measureKeyboard(keyboard, 854);
                assertEquals(keyboard.leftOccupation(), keyboard.rightOccupation());
                assertEquals(wait.getWidth(), fire.getWidth());
                assertEquals(wait.getHeight(), fire.getHeight());
                assertEquals(4 * wait.getHeight(), keyboard.getHeight());
                assertEquals(1f, ((LinearLayout.LayoutParams) fire.getLayoutParams()).weight, 0f);
                assertEquals(bronze, explore.getCurrentTextColor());
                assertEquals(expand.getCurrentTextColor(), rest.getCurrentTextColor());
                // Larger text can move context actions into More, without
                // changing either of the two fixed rows.
                int slots = keyboard.directSlots();
                if (scale == 1f) assertEquals(6, slots);
                assertEquals("探索", explore.getText().toString());
                assertEquals("自动\n战斗", fight.getText().toString());
                assertEquals("自动\n射击", fire.getText().toString());
                for (Button button : new Button[]{fight, fire}) {
                    assertTextSp(button, 13);
                    assertEquals(button.getText().toString().replace("\n", ""),
                            button.getContentDescription().toString());
                    assertEquals(2, button.getLineCount());
                    assertVisibleLabelsFit(button);
                }
                for (Button button : new Button[]{explore, rest, wait}) assertTextSp(button, 13);
                int[][] rows = {
                        {R.id.key_mobile_inventory, R.id.key_mobile_pickup},
                        {R.id.key_mobile_explore, R.id.key_mobile_autofight, R.id.key_mobile_autofire},
                        slots == 4 ? new int[]{R.id.key_context_0, R.id.key_context_1}
                                : new int[]{R.id.key_context_0, R.id.key_context_1, R.id.key_context_2},
                        slots == 4 ? new int[]{R.id.key_context_2, R.id.key_context_3}
                                : new int[]{R.id.key_context_3, R.id.key_context_4, R.id.key_context_5}
                };
                Rect bounds = new Rect();
                int left = mobile.getWidth() - keyboard.rightOccupation();
                for (int row = 0; row < rows.length; ++row) {
                    int columns = rows[row].length;
                    for (int col = 0; col < columns; ++col) {
                        Button button = keyboard.findViewById(rows[row][col]);
                        assertTouchTarget(button);
                        button.getDrawingRect(bounds);
                        mobile.offsetDescendantRectToMyCoords(button, bounds);
                        assertEquals(left + col * 3 * wait.getWidth() / columns, bounds.left);
                        assertEquals(left + (col + 1) * 3 * wait.getWidth() / columns, bounds.right);
                        assertEquals(row * wait.getHeight(), bounds.top);
                        assertEquals(wait.getHeight(), bounds.height());
                    }
                }
                keyboard.setInputContext(DCSSKeyboard.CONTEXT_NAVIGATION, 1, new String[6],
                        new int[]{13, 27, 0, 0, 0, 0});
                measureKeyboard(keyboard, 854);
                for (Button hidden : new Button[]{inventory, pickup, fight, fire})
                    assertEquals(View.INVISIBLE, hidden.getVisibility());
                assertEquals(View.VISIBLE, explore.getVisibility());
                assertEquals("确定", explore.getText().toString());
                assertEquals(Integer.toString(KeyEvent.KEYCODE_ENTER), explore.getTag());
                explore.getDrawingRect(bounds);
                mobile.offsetDescendantRectToMyCoords(explore, bounds);
                assertEquals(left, bounds.left);
                assertEquals(wait.getHeight(), bounds.top);
                assertEquals(bounds.bottom, keyboard.findViewById(R.id.keyboard_context_rows).getTop());
                keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 18, new String[6], actions);
                keyboard.setWindowGeometry(false, Math.round(411 * density),
                        Math.round(854 * density), 0, 0);
                measureKeyboard(keyboard, 411);
                assertEquals(portrait, compactRows(mobile));
                assertEquals(9f, ((LinearLayout.LayoutParams) fire.getLayoutParams()).weight, 0f);
                assertEquals(13.5f, ((LinearLayout.LayoutParams) explore.getLayoutParams()).weight, 0f);
                assertEquals(11f, ((LinearLayout.LayoutParams) wait.getLayoutParams()).weight, 0f);
                assertEquals("自动射击", fire.getText().toString());
                assertTextSp(fire, 12);
                assertTextSp(rest, 12);
                assertEquals(green, explore.getCurrentTextColor());
                assertEquals(purple, expand.getCurrentTextColor());
                assertEquals(bronze, rest.getCurrentTextColor());
            }
        });
    }

    private static List<String> compactRows(LinearLayout mobile) {
        List<String> keys = new ArrayList<>();
        for (int i = 0; i < 3; i++) {
            LinearLayout row = (LinearLayout) mobile.getChildAt(i);
            for (int j = 0; j < row.getChildCount(); j++) {
                Button key = (Button) row.getChildAt(j);
                keys.add(i + "/" + key.getId() + "/" + key.getText() + "/"
                        + ((LinearLayout.LayoutParams) key.getLayoutParams()).weight);
            }
        }
        return keys;
    }

    @Test
    public void narrowLandscapeMeasuresChineseAt130PercentAndRestoresPortrait() {
        InstrumentationRegistry.getInstrumentation().runOnMainSync(() -> {
            Context target = InstrumentationRegistry.getInstrumentation().getTargetContext();
            Configuration config = new Configuration(target.getResources().getConfiguration());
            config.setLocale(Locale.SIMPLIFIED_CHINESE);
            config.fontScale = 1.3f;
            Context context = new ContextThemeWrapper(
                    target.createConfigurationContext(config), R.style.CrawlTheme);
            DCSSKeyboard keyboard = new DCSSKeyboard(context);
            keyboard.initKeyboard(4, 0);
            keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 18, new String[6],
                    new int[] {53, 113, 114, DCSSKeyboard.INPUT_MORE_KEY, 0, 0});
            keyboard.setWindowGeometry(true, Math.round(600 * keyboard.getResources().getDisplayMetrics().density),
                    Math.round(360 * keyboard.getResources().getDisplayMetrics().density), 0, 0);
            measureKeyboard(keyboard, 600);
            assertTrue(keyboard.usingWings());
            assertEquals(4, keyboard.directSlots());
            Button expand = keyboard.findViewById(R.id.key_mobile_expand);
            assertTrue(expand.performLongClick());
            assertTrue(keyboard.wingsCollapsed());
            keyboard.restoreWings();
            assertFalse(keyboard.wingsCollapsed());
            Button wait = keyboard.findViewById(R.id.key_mobile_5);
            assertTouchTarget(wait);
            assertEquals(4 * wait.getHeight(), keyboard.getHeight());
            assertTouchTarget(keyboard.findViewById(R.id.key_context_3));
            assertTrue(expand.performClick());
            measureKeyboard(keyboard, 600);
            assertFalse(keyboard.usingWings());
            keyboard.updateLayout(keyboard.findViewById(R.id.key_compact_lower));
            measureKeyboard(keyboard, 600);
            keyboard.setWindowGeometry(false, Math.round(360 * keyboard.getResources().getDisplayMetrics().density),
                    Math.round(600 * keyboard.getResources().getDisplayMetrics().density), 0, 0);
            measureKeyboard(keyboard, 360);
            assertEquals(6, keyboard.directSlots());
            assertFalse(keyboard.usingWings());
        });
    }

    @Test
    public void fontChangesRefitRowsAndPreserveManualLayoutsAndContextLabels() {
        InstrumentationRegistry.getInstrumentation().runOnMainSync(() -> {
            Context target = InstrumentationRegistry.getInstrumentation().getTargetContext();
            // A private resource configuration keeps this fixture from changing
            // the device setting or another Activity's resources.
            Configuration initial = new Configuration(target.getResources().getConfiguration());
            initial.fontScale = 1.3f;
            Context context = new ContextThemeWrapper(
                    target.createConfigurationContext(initial), R.style.CrawlTheme);
            Resources resources = context.getResources();
            DCSSKeyboard keyboard = new DCSSKeyboard(context);
            DCSSKeyboardExtra extra = new DCSSKeyboardExtra(context);
            keyboard.initKeyboard(4, 160);
            extra.initKeyboard(2, 160);
            keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 0,
                    new String[] {"A", "B", "", "", "", ""},
                    new int[] {97, 98, 0, 0, 0, 0});
            keyboard.updateLayout(keyboard.findViewById(R.id.key_mobile_expand));
            for (int switchKey : new int[] {R.id.key_shift_lower, R.id.key_ctrl_upper,
                    R.id.key_123_ctrl, R.id.key_abc, R.id.key_compact_lower}) {
                keyboard.updateLayout(keyboard.findViewById(switchKey));
                int[] layouts = {R.id.keyboard_lower, R.id.keyboard_upper,
                        R.id.keyboard_ctrl, R.id.keyboard_numeric, R.id.keyboard_mobile};
                int[] visibility = new int[layouts.length];
                for (int i = 0; i < layouts.length; ++i) {
                    visibility[i] = keyboard.findViewById(layouts[i]).getVisibility();
                }
                for (float scale : new float[] {1.0f, 1.3f, 2.0f, 1.0f}) {
                    Configuration changed = new Configuration(initial);
                    changed.fontScale = scale;
                    changed.uiMode = (changed.uiMode & ~Configuration.UI_MODE_NIGHT_MASK)
                            | (scale == 1.0f ? Configuration.UI_MODE_NIGHT_NO
                                            : Configuration.UI_MODE_NIGHT_YES);
                    // Simulate Android updating existing view resources before
                    // delivering the Activity's configuration callback.
                    resources.updateConfiguration(changed, resources.getDisplayMetrics());
                    keyboard.refreshTextSizes();
                    extra.refreshTextSizes();
                    measureKeyboard(keyboard, 320);
                    assertTextSp(keyboard.findViewById(R.id.key_q), 12);
                    assertTextSp(keyboard.findViewById(R.id.key_mobile_expand), 18);
                    assertTextSp(keyboard.findViewById(R.id.key_context_0), 12);
                    assertTextSp(extra.findViewById(R.id.key_extra_7), 12);
                    assertVisibleLabelsFit(keyboard);
                    assertEquals(160, extra.findViewById(R.id.key_extra_7)
                            .getLayoutParams().height);
                    for (int i = 0; i < layouts.length; ++i) {
                        assertEquals(visibility[i], keyboard.findViewById(layouts[i]).getVisibility());
                    }
                    assertEquals("A", ((Button) keyboard.findViewById(R.id.key_context_0))
                            .getText().toString());
                    assertEquals(View.INVISIBLE, keyboard.findViewById(R.id.key_context_2)
                            .getVisibility());
                }
            }
        });
    }

    @Test
    public void narrowAndLargeFontLayoutsFitWithoutShrinkingOrContextResize() {
        InstrumentationRegistry.getInstrumentation().runOnMainSync(() -> {
            Context target = InstrumentationRegistry.getInstrumentation().getTargetContext();
            for (int densityDpi : new int[] {420, 540}) {
                for (String language : new String[] {"en", "zh-CN"}) {
                    for (int width : new int[] {320, 360, 411}) {
                        for (float scale : new float[] {1.0f, 1.3f, 2.0f}) {
                            Configuration config = new Configuration(
                                    target.getResources().getConfiguration());
                            config.fontScale = scale;
                            config.densityDpi = densityDpi;
                            config.screenWidthDp = width;
                            config.screenHeightDp = 640;
                            config.setLocale(Locale.forLanguageTag(language));
                            Context context = new ContextThemeWrapper(
                                    target.createConfigurationContext(config), R.style.CrawlTheme);
                            DCSSKeyboard keyboard = new DCSSKeyboard(context);
                            keyboard.initKeyboard(4, 0);
                            int height = 0;
                            int[] screens = {18, 1, 4, 7, 10, 6};
                            int[][] keys = {{'5', 'q', 'r', 'f', 'z', 'a'},
                                    {13, 27, -253, -254, 0, '!'},
                                    {13, 27, '-', '+', '.', -274},
                                    {13, 27, '<', '>', '\\', '^'},
                                    {13, 27, '/', '=', '-', -274},
                                    {' ', 27, 0, 0, 0, 0}};
                            for (int i = 0; i < screens.length; ++i) {
                                String[] labels = new String[6];
                                if (screens[i] == 6) {
                                    labels[0] = "Continue";
                                    labels[1] = context.getString(R.string.keyboard_skip_messages);
                                }
                                keyboard.setInputContext(i == 0 ? DCSSKeyboard.CONTEXT_GAME
                                                : DCSSKeyboard.CONTEXT_NAVIGATION,
                                        screens[i], labels, keys[i]);
                                measureKeyboard(keyboard, width);
                                if (i == 0) height = keyboard.getHeight();
                                assertEquals("context must not resize SDL", height, keyboard.getHeight());
                                assertVisibleLabelsFit(keyboard);
                                assertTextSp(keyboard.findViewById(R.id.key_q), 12);
                                assertTextSp(keyboard.findViewById(R.id.key_mobile_autofight), 12);
                                assertTextSp(keyboard.findViewById(R.id.key_mobile_autofire), 12);
                                assertTextSp(keyboard.findViewById(R.id.key_context_0), 12);
                                for (int id : new int[] {R.id.key_mobile_1, R.id.key_mobile_2,
                                        R.id.key_mobile_3, R.id.key_mobile_4, R.id.key_mobile_5,
                                        R.id.key_mobile_6, R.id.key_mobile_7, R.id.key_mobile_8,
                                        R.id.key_mobile_9, R.id.key_mobile_back,
                                        R.id.key_mobile_explore, R.id.key_mobile_expand,
                                        R.id.key_context_0, R.id.key_context_1}) {
                                    assertTouchTarget(keyboard.findViewById(id));
                                }
                                if (i == 0) {
                                    for (int id : new int[] {R.id.key_mobile_autofight,
                                            R.id.key_mobile_autofire, R.id.key_mobile_inventory,
                                            R.id.key_mobile_pickup, R.id.key_mobile_menu}) {
                                        assertTouchTarget(keyboard.findViewById(id));
                                    }
                                }
                            }
                            keyboard.setInputContext(DCSSKeyboard.CONTEXT_TEXT, 0,
                                    new String[6], new int[6]);
                            measureKeyboard(keyboard, width);
                            assertEquals(height, keyboard.getHeight());
                            assertEquals(View.VISIBLE,
                                    keyboard.findViewById(R.id.keyboard_lower).getVisibility());
                            assertVisibleLabelsFit(keyboard);
                            assertTouchTarget(keyboard.findViewById(R.id.key_enter));
                            assertTouchTarget(keyboard.findViewById(R.id.key_compact_lower));
                            assertTouchTarget(keyboard.findViewById(R.id.key_system_keyboard));
                            for (int key : new int[] {R.id.key_shift_lower, R.id.key_ctrl_upper,
                                    R.id.key_123_ctrl, R.id.key_abc, R.id.key_compact_lower}) {
                                keyboard.updateLayout(keyboard.findViewById(key));
                                measureKeyboard(keyboard, width);
                                assertEquals(height, keyboard.getHeight());
                                assertVisibleLabelsFit(keyboard);
                            }
                            keyboard.setInputContext(DCSSKeyboard.CONTEXT_NUMBER, 0,
                                    new String[6], new int[6]);
                            measureKeyboard(keyboard, width);
                            assertEquals(height, keyboard.getHeight());
                            // Number prompts open on digits with a decimal
                            // point and their own Enter key.
                            assertEquals(View.VISIBLE,
                                    keyboard.findViewById(R.id.keyboard_numeric).getVisibility());
                            assertVisibleLabelsFit(keyboard);
                            assertTouchTarget(keyboard.findViewById(R.id.key_num_enter));
                            assertTouchTarget(keyboard.findViewById(R.id.key_context_2));
                            // Leave a usable native view even on a shorter portrait
                            // display; fitting text must not put controls off-screen.
                            float density = context.getResources().getDisplayMetrics().density;
                            assertTrue(language + "/" + width + "/" + scale + " keyboard height "
                                    + height / density, height <= Math.round(440 * density));
                        }
                    }
                }
            }
        });
    }

    @Test
    public void textImeActionsAndExitPreserveEachPreviousManualLayout() {
        InstrumentationRegistry.getInstrumentation().runOnMainSync(() -> {
            Context target = InstrumentationRegistry.getInstrumentation().getTargetContext();
            Context context = new ContextThemeWrapper(target, R.style.CrawlTheme);
            for (int mode : new int[] {1, 2, 4}) {
                for (int layout : new int[] {R.id.keyboard_mobile, R.id.keyboard_lower,
                        R.id.keyboard_upper, R.id.keyboard_ctrl, R.id.keyboard_numeric}) {
                    DCSSKeyboard keyboard = new DCSSKeyboard(context);
                    keyboard.initKeyboard(mode, 0);
                    keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 0,
                            new String[6], new int[6]);
                    keyboard.updateLayout(keyboard.findViewById(R.id.key_mobile_expand));
                    int switchKey = layout == R.id.keyboard_mobile ? R.id.key_compact_lower
                            : layout == R.id.keyboard_upper ? R.id.key_shift_lower
                            : layout == R.id.keyboard_ctrl ? R.id.key_ctrl_lower
                            : layout == R.id.keyboard_numeric ? R.id.key_123_lower
                            : R.id.key_mobile_expand;
                    keyboard.updateLayout(keyboard.findViewById(switchKey));
                    int[] requests = {0};
                    keyboard.setSystemKeyboardAction(() -> ++requests[0]);
                    List<Integer> sentKeys = new ArrayList<>();
                    StringBuilder committed = new StringBuilder();
                    keyboard.setInputConnection(new BaseInputConnection(keyboard, true) {
                        @Override
                        public boolean sendKeyEvent(KeyEvent event) {
                            if (event.getAction() == KeyEvent.ACTION_DOWN) {
                                sentKeys.add(event.getKeyCode());
                            }
                            return true;
                        }

                        @Override
                        public boolean commitText(CharSequence text, int position) {
                            committed.append(text);
                            return true;
                        }
                    });
                    for (int textContext : new int[] {DCSSKeyboard.CONTEXT_TEXT,
                            DCSSKeyboard.CONTEXT_NUMBER}) {
                        keyboard.setInputContext(textContext, 0, new String[6], new int[6]);
                        boolean number = textContext == DCSSKeyboard.CONTEXT_NUMBER;
                        assertEquals(View.VISIBLE, keyboard.findViewById(number
                                ? R.id.keyboard_numeric : R.id.keyboard_lower).getVisibility());
                        if (number) {
                            // A decimal target is typed and confirmed without
                            // leaving the digit layout.
                            keyboard.findViewById(R.id.key_num_1).performClick();
                            keyboard.findViewById(R.id.key_num_dot).performClick();
                            keyboard.findViewById(R.id.key_num_5).performClick();
                            keyboard.findViewById(R.id.key_num_enter).performClick();
                            assertEquals("1.5", committed.toString());
                            assertEquals(Arrays.asList(KeyEvent.KEYCODE_ENTER), sentKeys);
                            assertEquals(View.VISIBLE, keyboard.findViewById(
                                    R.id.keyboard_numeric).getVisibility());
                            committed.setLength(0);
                            sentKeys.clear();
                        }
                        for (int key : new int[] {R.id.key_mobile_expand, R.id.key_shift_lower,
                                R.id.key_ctrl_upper, R.id.key_123_ctrl}) {
                            keyboard.updateLayout(keyboard.findViewById(key));
                            assertEquals(View.VISIBLE,
                                    keyboard.findViewById(R.id.key_system_keyboard).getVisibility());
                            keyboard.findViewById(R.id.key_system_keyboard).performClick();
                        }
                        keyboard.updateLayout(keyboard.findViewById(R.id.key_abc));
                        keyboard.findViewById(R.id.key_compact_lower).performClick();
                        assertEquals(View.VISIBLE,
                                keyboard.findViewById(R.id.keyboard_mobile).getVisibility());
                        keyboard.findViewById(R.id.key_context_2).performClick();
                        keyboard.findViewById(R.id.key_context_0).performClick();
                        keyboard.findViewById(R.id.key_context_1).performClick();
                        assertEquals(Arrays.asList(KeyEvent.KEYCODE_ENTER, KeyEvent.KEYCODE_ESCAPE),
                                sentKeys);
                        sentKeys.clear();
                        keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 0,
                                new String[6], new int[6]);
                        assertEquals(View.VISIBLE, keyboard.findViewById(layout).getVisibility());
                        assertEquals(View.INVISIBLE,
                                keyboard.findViewById(R.id.key_system_keyboard).getVisibility());
                    }
                    assertEquals(10, requests[0]);
                }
            }
        });
    }

    @Test
    public void contextualActionCancelsHeldAutofireWhileRemainingInGameplay() {
        InstrumentationRegistry.getInstrumentation().runOnMainSync(() -> {
            Context target = InstrumentationRegistry.getInstrumentation().getTargetContext();
            Context context = new ContextThemeWrapper(target, R.style.CrawlTheme);
            DCSSKeyboard keyboard = new DCSSKeyboard(context);
            keyboard.initKeyboard(4, 0);
            StringBuilder committed = new StringBuilder();
            keyboard.setInputConnection(new BaseInputConnection(keyboard, true) {
                @Override
                public boolean sendKeyEvent(KeyEvent event) {
                    return true;
                }

                @Override
                public boolean commitText(CharSequence text, int position) {
                    committed.append(text);
                    return true;
                }
            });
            keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 0,
                    new String[] {"Rest", "Quaff", "Read", "Fire", "Cast", "Ability"},
                    new int[] {'5', 'q', 'r', 'f', 'z', 'a'});
            measureKeyboard(keyboard, 360);

            Button autofire = keyboard.findViewById(R.id.key_mobile_autofire);
            Button contextRest = keyboard.findViewById(R.id.key_context_0);
            assertTrue(autofire.performLongClick());
            assertEquals("p", committed.toString());
            assertSame(autofire, keyboard.activeRepeatingButton());
            assertTrue(keyboard.hasPendingAutofightRepeat());

            assertTrue(contextRest.performClick());
            assertEquals("p5", committed.toString());
            assertNull(keyboard.activeRepeatingButton());
            assertFalse(keyboard.hasPendingAutofightRepeat());
        });
    }

    @Test
    public void releasingPreviousRepeatButtonPreservesCurrentRepeatOwner() {
        InstrumentationRegistry.getInstrumentation().runOnMainSync(() -> {
            Context target = InstrumentationRegistry.getInstrumentation().getTargetContext();
            Context context = new ContextThemeWrapper(target, R.style.CrawlTheme);
            DCSSKeyboard keyboard = new DCSSKeyboard(context);
            keyboard.initKeyboard(4, 0);
            List<Integer> sentKeys = new ArrayList<>();
            StringBuilder committed = new StringBuilder();
            keyboard.setInputConnection(new BaseInputConnection(keyboard, true) {
                @Override
                public boolean sendKeyEvent(KeyEvent event) {
                    if (event.getAction() == KeyEvent.ACTION_DOWN) {
                        sentKeys.add(event.getKeyCode());
                    }
                    return true;
                }

                @Override
                public boolean commitText(CharSequence text, int position) {
                    committed.append(text);
                    return true;
                }
            });
            keyboard.setInputContext(DCSSKeyboard.CONTEXT_GAME, 0,
                    new String[6], new int[6]);
            measureKeyboard(keyboard, 360);

            Button autofight = keyboard.findViewById(R.id.key_mobile_autofight);
            Button autofire = keyboard.findViewById(R.id.key_mobile_autofire);

            assertTrue(autofight.performLongClick());
            assertEquals(Arrays.asList(KeyEvent.KEYCODE_TAB), sentKeys);
            assertSame(autofight, keyboard.activeRepeatingButton());
            assertTrue(keyboard.hasPendingAutofightRepeat());

            assertTrue(autofire.performLongClick());
            assertEquals("p", committed.toString());
            assertSame(autofire, keyboard.activeRepeatingButton());
            assertTrue(keyboard.hasPendingAutofightRepeat());

            dispatchTouchAction(autofight, MotionEvent.ACTION_UP);
            assertSame(autofire, keyboard.activeRepeatingButton());
            assertTrue(keyboard.hasPendingAutofightRepeat());

            dispatchTouchAction(autofight, MotionEvent.ACTION_CANCEL);
            assertSame(autofire, keyboard.activeRepeatingButton());
            assertTrue(keyboard.hasPendingAutofightRepeat());

            dispatchTouchAction(autofire, MotionEvent.ACTION_UP);
            assertNull(keyboard.activeRepeatingButton());
            assertFalse(keyboard.hasPendingAutofightRepeat());
        });
    }

    private static void dispatchTouchAction(View view, int action) {
        MotionEvent event = MotionEvent.obtain(0, 0, action,
                view.getWidth() / 2f, view.getHeight() / 2f, 0);
        try {
            view.dispatchTouchEvent(event);
        } finally {
            event.recycle();
        }
    }

    private static void measureKeyboard(DCSSKeyboard keyboard, int widthDp) {
        int width = Math.round(widthDp * keyboard.getResources().getDisplayMetrics().density);
        keyboard.measure(View.MeasureSpec.makeMeasureSpec(width, View.MeasureSpec.EXACTLY),
                View.MeasureSpec.makeMeasureSpec(0, View.MeasureSpec.UNSPECIFIED));
        keyboard.layout(0, 0, width, keyboard.getMeasuredHeight());
    }

    private static void assertTouchTarget(Button button) {
        int minimum = Math.round(48 * button.getResources().getDisplayMetrics().density);
        assertEquals(View.VISIBLE, button.getVisibility());
        assertTrue(button.getWidth() + 1 >= minimum);
        assertTrue(button.getHeight() >= minimum);
    }

    private static void assertVisibleLabelsFit(View view) {
        if (view.getVisibility() != View.VISIBLE) return;
        if (view instanceof Button) {
            Button button = (Button) view;
            Layout text = button.getLayout();
            String label = button.getText().toString();
            assertTrue(label + " has a text layout", text != null);
            int width = button.getWidth() - button.getCompoundPaddingLeft()
                    - button.getCompoundPaddingRight();
            int height = button.getHeight() - button.getCompoundPaddingTop()
                    - button.getCompoundPaddingBottom();
            assertTrue(label + " text height " + text.getHeight() + " exceeds " + height,
                    text.getHeight() <= height);
            assertEquals(label.length(), text.getLineEnd(text.getLineCount() - 1));
            Rect ink = new Rect();
            for (int line = 0; line < text.getLineCount(); ++line) {
                assertEquals(label + " must not ellipsize", 0, text.getEllipsisCount(line));
                // Android can keep a trailing wrap-space beyond the line's
                // width. It has no ink; getLineMax excludes that whitespace.
                assertTrue(label + " text width " + text.getLineMax(line) + " exceeds " + width,
                        text.getLineMax(line) <= width + 1);
                button.getPaint().getTextBounds(label, text.getLineStart(line),
                        text.getLineEnd(line), ink);
                assertTrue(label + " ink outside content width",
                        text.getLineLeft(line) + ink.left >= -1
                        && text.getLineLeft(line) + ink.right <= width + 1);
                assertTrue(label + " ink outside content height",
                        text.getLineBaseline(line) + ink.top >= 0
                        && text.getLineBaseline(line) + ink.bottom <= text.getHeight());
            }
            assertContentInsidePaintedKey(button);
        } else if (view instanceof ViewGroup) {
            ViewGroup group = (ViewGroup) view;
            for (int i = 0; i < group.getChildCount(); ++i) {
                View child = group.getChildAt(i);
                if (child.getVisibility() == View.VISIBLE) {
                    assertTrue("child below keyboard", child.getBottom() <= group.getHeight());
                    assertTrue("child outside keyboard", child.getRight() <= group.getWidth());
                    assertTrue(child.getTop() >= 0 && child.getLeft() >= 0);
                }
                assertVisibleLabelsFit(child);
            }
        }
    }

    // Layout-versus-View checks alone missed text drawn into the transparent
    // AppCompat background insets. Rasterize the real background independently
    // of production sizing and keep the text content inside its coloured face.
    private static void assertContentInsidePaintedKey(Button button) {
        int width = button.getWidth();
        int height = button.getHeight();
        Bitmap bitmap = Bitmap.createBitmap(width, height, Bitmap.Config.ARGB_8888);
        Drawable background = button.getBackground();
        Rect previous = new Rect(background.getBounds());
        try {
            background.setBounds(0, 0, width, height);
            background.draw(new Canvas(bitmap));
            int left = 0;
            while (left < width && Color.alpha(bitmap.getPixel(left, height / 2)) == 0) ++left;
            int right = width;
            while (right > left && Color.alpha(bitmap.getPixel(right - 1, height / 2)) == 0) --right;
            int top = 0;
            while (top < height && Color.alpha(bitmap.getPixel(width / 2, top)) == 0) ++top;
            int bottom = height;
            while (bottom > top && Color.alpha(bitmap.getPixel(width / 2, bottom - 1)) == 0) --bottom;
            assertTrue("key background is painted", left < right && top < bottom);
            assertTrue(button.getText() + " content outside painted key",
                    button.getCompoundPaddingLeft() >= left
                    && width - button.getCompoundPaddingRight() <= right
                    && button.getCompoundPaddingTop() >= top
                    && height - button.getCompoundPaddingBottom() <= bottom);
        } finally {
            background.setBounds(previous);
            bitmap.recycle();
        }
    }

    private static void assertTextSp(Button button, float sp) {
        // XML inflation rounds the initial text dimension to whole pixels;
        // converting that back to sp can retain a subpixel rounding difference.
        assertEquals(TypedValue.applyDimension(TypedValue.COMPLEX_UNIT_SP, sp,
                button.getResources().getDisplayMetrics()), button.getTextSize(), 1.0f);
    }
}
