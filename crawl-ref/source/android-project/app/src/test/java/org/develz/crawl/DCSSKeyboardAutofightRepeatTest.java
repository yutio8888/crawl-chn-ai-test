package org.develz.crawl;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertFalse;
import static org.junit.Assert.assertNull;
import static org.junit.Assert.assertSame;
import static org.junit.Assert.assertTrue;

import org.junit.Test;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public class DCSSKeyboardAutofightRepeatTest {
    private static final class FakeScheduler implements DCSSKeyboard.RepeatScheduler {
        Runnable pending;
        long lastDelayMs = -1;
        int cancelCount;

        @Override
        public void schedule(long delayMs, Runnable task) {
            lastDelayMs = delayMs;
            pending = task;
        }

        @Override
        public void cancel() {
            ++cancelCount;
            pending = null;
        }

        void runPending() {
            Runnable task = pending;
            pending = null;
            if (task != null) {
                task.run();
            }
        }
    }

    @Test
    public void rotationCancelsQueuedFireAndFight() {
        FakeScheduler scheduler = new FakeScheduler();
        DCSSKeyboard.RepeatController<String> repeat = new DCSSKeyboard.RepeatController<>(scheduler);
        List<String> fired = new ArrayList<>();
        for (String key : Arrays.asList("fire", "fight")) {
            repeat.start(key, fired::add);
            Runnable queued = scheduler.pending;
            repeat.cancel();
            queued.run();
            assertNull(repeat.owner());
            assertFalse(repeat.isScheduled());
            assertNull(scheduler.pending);
        }
        assertEquals(Arrays.asList("fire", "fight"), fired);
    }

    @Test
    public void heldKeyKeepsRepeatingUpToTheCap() {
        for (int sent = 0; sent < DCSSKeyboard.AUTOFIGHT_MAX_REPEATS; ++sent) {
            assertEquals(DCSSKeyboard.AUTOFIGHT_REPEAT_INTERVAL_MS,
                    DCSSKeyboard.autofightRepeatDelayMs(sent));
        }
    }

    @Test
    public void repeatStopsAtTheCap() {
        assertEquals(-1, DCSSKeyboard.autofightRepeatDelayMs(
                DCSSKeyboard.AUTOFIGHT_MAX_REPEATS));
        assertEquals(-1, DCSSKeyboard.autofightRepeatDelayMs(
                DCSSKeyboard.AUTOFIGHT_MAX_REPEATS + 1));
    }

    @Test
    public void holdStaysWithinAReasonableBound() {
        long total = DCSSKeyboard.AUTOFIGHT_MAX_REPEATS
                * DCSSKeyboard.AUTOFIGHT_REPEAT_INTERVAL_MS;
        assertTrue("a single hold should not drive the game for minutes",
                total <= 30000);
    }

    @Test
    public void releasingPreviousRepeatButtonDoesNotCancelCurrentOwner() {
        FakeScheduler scheduler = new FakeScheduler();
        DCSSKeyboard.RepeatController<String> controller =
                new DCSSKeyboard.RepeatController<>(scheduler);
        List<String> fired = new ArrayList<>();
        String autofight = "autofight";
        String autofire = "autofire";

        controller.start(autofight, fired::add);
        assertSame(autofight, controller.owner());
        assertTrue(controller.isScheduled());

        controller.start(autofire, fired::add);
        assertSame(autofire, controller.owner());
        assertTrue(controller.isScheduled());

        assertFalse(controller.onRelease(autofight));
        assertSame(autofire, controller.owner());
        assertTrue(controller.isScheduled());

        scheduler.runPending();
        assertEquals(Arrays.asList(autofight, autofire, autofire), fired);
        assertTrue(controller.isScheduled());

        assertTrue(controller.onRelease(autofire));
        assertNull(controller.owner());
        assertFalse(controller.isScheduled());
        assertNull(scheduler.pending);
    }

    @Test
    public void cancellingRepeatStopsFurtherScheduledTicks() {
        FakeScheduler scheduler = new FakeScheduler();
        DCSSKeyboard.RepeatController<String> controller =
                new DCSSKeyboard.RepeatController<>(scheduler);
        List<String> fired = new ArrayList<>();

        controller.start("autofire", fired::add);
        assertEquals(Collections.singletonList("autofire"), fired);
        assertTrue(controller.isScheduled());

        controller.cancel();
        assertNull(controller.owner());
        assertFalse(controller.isScheduled());
        assertNull(scheduler.pending);

        scheduler.runPending();
        assertEquals(Collections.singletonList("autofire"), fired);
    }

    @Test
    public void repeatStopsAndClearsOwnerAtCap() {
        FakeScheduler scheduler = new FakeScheduler();
        DCSSKeyboard.RepeatController<String> controller =
                new DCSSKeyboard.RepeatController<>(scheduler);
        List<String> fired = new ArrayList<>();

        controller.start("autofire", fired::add);
        while (scheduler.pending != null) {
            scheduler.runPending();
        }

        assertEquals(DCSSKeyboard.AUTOFIGHT_MAX_REPEATS, fired.size());
        assertNull(controller.owner());
        assertFalse(controller.isScheduled());
    }

    @Test
    public void reentrantCancelDuringTickDoesNotReschedule() {
        FakeScheduler scheduler = new FakeScheduler();
        DCSSKeyboard.RepeatController<String> controller =
                new DCSSKeyboard.RepeatController<>(scheduler);
        List<String> fired = new ArrayList<>();

        controller.start("autofire", btn -> {
            fired.add(btn);
            controller.cancel();
        });

        assertEquals(Collections.singletonList("autofire"), fired);
        assertNull(controller.owner());
        assertFalse(controller.isScheduled());
        assertNull(scheduler.pending);
    }
}
