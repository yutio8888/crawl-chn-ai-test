package org.develz.crawl;

import android.app.Activity;
import android.content.ComponentName;
import android.content.Context;
import android.content.SharedPreferences;
import android.content.res.Configuration;
import android.graphics.Color;
import android.widget.FrameLayout;

import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

/** Shared window policy for the launcher's pages, which handle rotation in place. */
final class AuxiliaryPage extends FrameLayout {
    private Insets safe = Insets.NONE;

    static SharedPreferences preferences(Context context) {
        // Match Activity.getPreferences() even for builds with a custom application ID.
        String name = new ComponentName(context, DCSSLauncher.class).getShortClassName();
        return context.getSharedPreferences(name.startsWith(".") ? name.substring(1) : name,
                Context.MODE_PRIVATE);
    }

    static void applyOrientation(Activity activity) {
        int choice = preferences(activity).getInt("screen_orientation", 0);
        int requested = DungeonCrawlStoneSoup.orientationFor(choice);
        if (activity.getRequestedOrientation() != requested) {
            activity.setRequestedOrientation(requested);
        }
    }

    static void install(Activity activity, int layout) {
        applyOrientation(activity);
        AuxiliaryPage page = new AuxiliaryPage(activity);
        activity.getLayoutInflater().inflate(layout, page);
        activity.setContentView(page);
    }

    private AuxiliaryPage(Context context) {
        super(context);
        setBackgroundColor(Color.BLACK);
        ViewCompat.setOnApplyWindowInsetsListener(this, (view, insets) -> {
            safe = insets.getInsets(WindowInsetsCompat.Type.systemBars()
                    | WindowInsetsCompat.Type.displayCutout());
            requestLayout();
            // Existing fitsSystemWindows children still handle vertical insets and IME.
            return insets.inset(safe.left, 0, safe.right, 0);
        });
    }

    static int gutter(boolean landscape, int width, int left, int right, float density) {
        if (!landscape) return 0;
        return Math.max(0, width - left - right - Math.round(640 * density)) / 2;
    }

    @Override
    protected void onMeasure(int widthSpec, int heightSpec) {
        boolean landscape = getResources().getConfiguration().orientation
                == Configuration.ORIENTATION_LANDSCAPE;
        int extra = gutter(landscape, MeasureSpec.getSize(widthSpec), safe.left, safe.right,
                getResources().getDisplayMetrics().density);
        setPadding(safe.left + extra, 0, safe.right + extra, 0);
        super.onMeasure(widthSpec, heightSpec);
    }
}
