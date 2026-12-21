package org.develz.crawl;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertTrue;
import static org.junit.Assert.assertFalse;

import android.content.pm.ActivityInfo;
import android.view.View;
import org.junit.Test;
import java.io.File;
import java.util.HashSet;
import java.util.Set;
import javax.xml.parsers.DocumentBuilderFactory;
import org.w3c.dom.NodeList;

public class DCSSKeyboardLandscapeTest {
    @Test
    public void orientationFollowsUserByDefault() {
        assertEquals(ActivityInfo.SCREEN_ORIENTATION_USER, DungeonCrawlStoneSoup.orientationFor(0));
        assertEquals(ActivityInfo.SCREEN_ORIENTATION_USER, DungeonCrawlStoneSoup.orientationFor(-1));
        assertEquals(ActivityInfo.SCREEN_ORIENTATION_USER_PORTRAIT,
                DungeonCrawlStoneSoup.orientationFor(1));
        assertEquals(ActivityInfo.SCREEN_ORIENTATION_USER_LANDSCAPE,
                DungeonCrawlStoneSoup.orientationFor(2));
    }

    @Test
    public void allPagesAllowUserOrientation() throws Exception {
        NodeList pages = DocumentBuilderFactory.newInstance().newDocumentBuilder()
                .parse(new File("src/main/AndroidManifest.xml")).getElementsByTagName("activity");
        Set<String> names = new HashSet<>();
        for (int i = 0; i < pages.getLength(); ++i) {
            org.w3c.dom.NamedNodeMap attributes = pages.item(i).getAttributes();
            names.add(attributes.getNamedItem("android:name").getNodeValue());
            assertEquals("user", attributes.getNamedItem("android:screenOrientation").getNodeValue());
            String changes = "|" + attributes.getNamedItem("android:configChanges").getNodeValue() + "|";
            for (String key : new String[]{"screenSize", "screenLayout", "smallestScreenSize",
                    "orientation", "keyboard", "keyboardHidden"})
                assertTrue(changes, changes.contains("|" + key + "|"));
            assertFalse(changes.contains("|density|"));
            assertFalse(changes.contains("|locale|"));
        }
        for (String name : new String[]{".DCSSLauncher", ".DungeonCrawlStoneSoup",
                ".DCSSTextViewer", ".DCSSTextEditor", ".DCSSMorgue", ".DCSSMods"}) {
            assertTrue(name, names.contains(name));
        }
    }

    @Test
    public void rootResizeInvalidatesMeasurementsEvenOnOneAxis() {
        DCSSKeyboard.WindowGeometry window = new DCSSKeyboard.WindowGeometry();
        for (int[] size : new int[][]{{411, 914, 0}, {960, 720, 1}, {1280, 720, 1},
                {1280, 800, 1}, {600, 560, 0}, {500, 360, 0}, {600, 360, 1},
                {600, 220, 0}, {411, 914, 0}}) {
            int w = size[0], h = size[1];
            assertTrue(window.update(w > h, w, h, 8, 8, 1f));
            assertEquals(-1, window.configuredWidth);
            assertEquals(size[2] == 1, window.landscape);
            if (!window.landscape) assertTrue(5 * window.dockRowLimit(1f, DCSSKeyboard.CONTEXT_GAME) < h);
            window.configuredWidth = w;
            assertFalse(window.update(w > h, w, h, 8, 8, 1f));
            assertEquals(w, window.configuredWidth);
        }
        assertTrue(window.update(false, 411, 914, 0, 8, 1f));
        assertEquals(-1, window.configuredWidth);
    }

    @Test
    public void fullKeyboardKeepsPromptVisibleAfterLiveResize() {
        DCSSKeyboard.WindowGeometry window = new DCSSKeyboard.WindowGeometry();
        for (int context : new int[]{DCSSKeyboard.CONTEXT_TEXT, DCSSKeyboard.CONTEXT_NUMBER}) {
            for (int density : new int[]{1, 2, 3}) {
                int requested = 60 * density;
                window.update(true, 1280 * density, 800 * density, 0, 0, density);
                assertTrue(window.dockRowLimit(density, context) >= requested);
                for (int dp : new int[]{280, 240, 320}) {
                    window.configuredWidth = window.width;
                    assertTrue(window.update(true, 800 * density, dp * density, 0, 0, density));
                    assertTrue(window.landscape);
                    assertEquals(-1, window.configuredWidth);
                    int row = Math.min(requested, window.dockRowLimit(density, context));
                    assertTrue(row >= 32 * density);
                    assertEquals(80 * density, window.height - 5 * row);
                    assertTrue(window.dockRowLimit(density, DCSSKeyboard.CONTEXT_GAME) > row);
                }
            }
        }
    }

    @Test
    public void holdConsumesReleaseAndOnlyLastsWhileSideControlsFit() {
        DCSSKeyboard.WindowGeometry window = new DCSSKeyboard.WindowGeometry();
        int[] opens = {0};
        Runnable tap = () -> opens[0]++;
        window.update(true, 960, 720, 8, 8, 1f);
        assertTrue(window.expandKey(true, tap));
        assertTrue(window.collapsed);
        window.expandKey(false, tap);
        assertEquals(0, opens[0]);
        window.update(true, 1280, 800, 8, 8, 1f);
        assertTrue(window.collapsed);
        window.restore();
        assertFalse(window.collapsed);
        window.expandKey(false, tap);
        assertEquals(1, opens[0]);
        for (int w : new int[]{500, 320}) {
            window.update(true, 960, 720, 8, 8, 1f);
            window.expandKey(true, tap);
            window.update(w > 360, w, 360, 8, 8, 1f);
            assertFalse(window.collapsed);
            assertFalse(window.expandKey(true, tap));
        }
        assertFalse(new DCSSKeyboard.WindowGeometry().collapsed);
    }

    @Test
    public void onlyWideLandscapeCentersWithinSafeWidth() {
        assertEquals(0, AuxiliaryPage.gutter(false, 1800, 0, 0, 2f));
        assertEquals(0, AuxiliaryPage.gutter(true, 1320, 48, 24, 2f));
        assertEquals(144, AuxiliaryPage.gutter(true, 1640, 48, 24, 2f));
        assertEquals(144, AuxiliaryPage.gutter(true, 1640, 24, 48, 2f));
        assertEquals(80, AuxiliaryPage.gutter(true, 800, 0, 0, 1f));
    }

    @Test
    public void fourRowsPreserveEveryFixedKeyExactlyOnce() {
        Set<Integer> keys = new HashSet<>();
        for (int row = 0; row < 4; ++row)
            for (int col = 0; col < 3; ++col)
                assertTrue(keys.add(DCSSKeyboard.wingKeyIndex(0, row, col)));
        for (int row = 0; row < 2; ++row)
            for (int col = 0; col < row + 2; ++col)
                assertTrue(keys.add(DCSSKeyboard.wingKeyIndex(1, row, col)));
        for (int key = 0; key < 17; ++key) assertTrue(keys.contains(key));
        assertEquals(14, DCSSKeyboard.wingKeyIndex(0, 0, 0));
        assertEquals(6, DCSSKeyboard.wingKeyIndex(0, 2, 1));
        assertEquals(8, DCSSKeyboard.wingKeyIndex(1, 0, 0));
        assertEquals(9, DCSSKeyboard.wingKeyIndex(1, 0, 1));
        assertEquals(3, DCSSKeyboard.wingKeyIndex(1, 1, 0));
        assertEquals(4, DCSSKeyboard.wingKeyIndex(1, 1, 1));
        assertEquals(10, DCSSKeyboard.wingKeyIndex(1, 1, 2));
    }

    @Test
    public void bothWingsUseWholeEqualCellsAndRestoreXmlWeights() {
        assertEquals(156, DCSSKeyboard.wingWidth(600, 320, 16, 1f));
        assertEquals(171, DCSSKeyboard.wingWidth(800, 360, 16, 1f));
        assertEquals(180, DCSSKeyboard.wingWidth(1024, 450, 16, 1f));
        assertEquals(474, DCSSKeyboard.wingWidth(2243, 1080, 16, 2.625f));
        assertEquals(180, DCSSKeyboard.wingWidth(914, 411, 16, 1f));
        assertEquals(474, DCSSKeyboard.wingWidth(2400, 1080, 42, 2.625f));
        for (float weight : new float[]{1f, 9f, 11f, 13.5f}) {
            assertEquals(1f, DCSSKeyboard.compactWeight(true, weight), 0f);
            assertEquals(weight, DCSSKeyboard.compactWeight(false, weight), 0f);
        }
    }

    @Test
    public void tabletWingsShareThreeEqualColumnsAndLeaveRoomForDungeon() {
        assertEquals(240, DCSSKeyboard.wingWidth(1280, 800, 16, 1f));
        assertEquals(180, DCSSKeyboard.wingWidth(1280, 539, 16, 1f));
        for (float density : new float[]{1f, 2f, 2.625f}) {
            int previous = 0;
            for (int dp = 1024; dp <= 1440; ++dp) {
                int width = Math.round(dp * density);
                int edges = Math.round(16 * density);
                int wing = DCSSKeyboard.wingWidth(width, Math.round(800 * density), edges, density);
                assertEquals(0, wing % 3);
                assertTrue(wing >= previous && wing <= 240 * density);
                assertTrue(width - edges - 2 * wing >= 640 * density);
                previous = wing;
            }
        }
    }

    @Test
    public void combatLabelsAlwaysSplitIntoPairsAndContextLabelsOnlyOnOverflow() {
        for (float width : new float[]{136, 148, 148.5f, 176}) {
            assertEquals("自动\n战斗", DCSSKeyboard.formatBalancedButtonLabel(
                    R.id.key_mobile_autofight, "自动战斗", width, 148));
            assertEquals("自动\n射击", DCSSKeyboard.formatBalancedButtonLabel(
                    R.id.key_mobile_autofire, "自动射击", width, 148));
            assertEquals(width > 148 ? "上个\n目标" : "上个目标",
                    DCSSKeyboard.formatBalancedButtonLabel(R.id.key_context_0, "上个目标", width, 148));
        }
        for (String label : new String[]{"探索", "确定", "上个目标A", "Auto-fire", "第1目标", "自动\n射击"})
            assertEquals(label, DCSSKeyboard.formatBalancedButtonLabel(
                    R.id.key_mobile_autofire, label, 180, 100));
    }

    @Test
    public void wingsOnlyAccentRepeatAndPrimaryActions() {
        for (int id : new int[]{R.id.key_mobile_autofight, R.id.key_mobile_autofire})
            assertEquals(DCSSKeyboard.STYLE_COMBAT,
                    DCSSKeyboard.compactStyle(true, id, DCSSKeyboard.STYLE_COMBAT));
        assertEquals(DCSSKeyboard.STYLE_BRONZE, DCSSKeyboard.compactStyle(
                true, R.id.key_mobile_explore, DCSSKeyboard.STYLE_EXPLORE));
        assertEquals(DCSSKeyboard.STYLE_BRONZE, DCSSKeyboard.compactStyle(
                true, R.id.key_mobile_explore, DCSSKeyboard.STYLE_BRONZE));
        assertEquals(DCSSKeyboard.STYLE_BRONZE, DCSSKeyboard.compactStyle(
                true, R.id.key_mobile_5, DCSSKeyboard.STYLE_BRONZE));
        assertEquals(DCSSKeyboard.STYLE_DPAD, DCSSKeyboard.compactStyle(
                true, R.id.key_mobile_5, DCSSKeyboard.STYLE_DPAD));
        for (int id : new int[]{R.id.key_mobile_expand, R.id.key_mobile_pickup,
                R.id.key_mobile_inventory, R.id.key_context_0}) {
            for (int slot = 0; slot < 6; slot++) {
                int style = DCSSKeyboard.semanticGroupForContextKey(18, slot, 'a');
                assertEquals(DCSSKeyboard.STYLE_NEUTRAL, DCSSKeyboard.compactStyle(true, id, style));
                assertEquals(style, DCSSKeyboard.compactStyle(false, id, style));
            }
        }
    }

    @Test
    public void measuredThirdLineMovesActionsIntoMore() {
        assertEquals(6, 2 * DCSSKeyboard.wingColumns(2));
        assertEquals(4, 2 * DCSSKeyboard.wingColumns(3));
        assertEquals(R.string.keyboard_more, DCSSKeyboard.contextLabelResource(
                18, 3, DCSSKeyboard.INPUT_MORE_KEY));
        assertEquals(6, 2 * DCSSKeyboard.wingColumns(1));
    }

    @Test
    public void wingsRespectRequestedHeightAndSafeArea() {
        assertEquals(56, DCSSKeyboard.wingRowHeight(56, 48, 320));
        assertEquals(64, DCSSKeyboard.wingRowHeight(56, 64, 320));
        assertEquals(48, DCSSKeyboard.wingRowHeight(56, 48, 192));
        assertEquals(40, DCSSKeyboard.wingRowHeight(56, 48, 160));
    }

    @Test
    public void onlyLandscapeNonTextDropsToolbarSpace() {
        for (int context : new int[] {DCSSKeyboard.CONTEXT_GAME, DCSSKeyboard.CONTEXT_NAVIGATION}) {
            assertEquals(View.GONE, DCSSKeyboard.toolbarVisibility(true, context));
            assertEquals(View.INVISIBLE, DCSSKeyboard.toolbarVisibility(false, context));
        }
        for (int context : new int[] {DCSSKeyboard.CONTEXT_TEXT, DCSSKeyboard.CONTEXT_NUMBER})
            assertEquals(View.VISIBLE, DCSSKeyboard.toolbarVisibility(true, context));
    }
}
