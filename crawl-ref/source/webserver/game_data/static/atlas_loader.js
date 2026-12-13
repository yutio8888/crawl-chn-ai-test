// Each attempt gets its own image. A late event or decode from the first
// request must never satisfy the fallback, or replace a successful PNG.
define(function () {
    "use strict";

    function loadImage(placeholder, url, signal)
    {
        var image = placeholder.cloneNode(false);
        var timer, cancel;
        return new Promise(function (resolve, reject) {
            cancel = function () { reject(new Error("Atlas load cancelled")); };
            if (signal.aborted)
                return cancel();
            signal.addEventListener("abort", cancel);
            // Cover the whole attempt, including decode after load.
            timer = setTimeout(function () {
                reject(new Error("Atlas timeout: " + url));
            }, 30000);
            image.onerror = function () {
                reject(new Error("Cannot load " + url));
            };
            image.onload = function () {
                Promise.resolve().then(function () {
                    if (image.decode)
                        return image.decode();
                }).then(function () {
                    if (!image.naturalWidth || !image.naturalHeight ||
                        (+image.dataset.width && image.naturalWidth !== +image.dataset.width) ||
                        (+image.dataset.height && image.naturalHeight !== +image.dataset.height))
                    {
                        throw new Error("Invalid atlas size for " + url);
                    }
                    resolve(image);
                }).catch (reject);
            };
            image.src = url;
        }).finally(function () {
            signal.removeEventListener("abort", cancel);
            clearTimeout(timer);
            image.onload = image.onerror = null;
        }).catch (function (error) {
            image.removeAttribute("src");
            throw error;
        });
    }

    return function (images, batch = new AbortController()) {
        const signal = batch.signal;
        return Promise.all(Array.prototype.map.call(images, function (image) {
            function loadPNG() {
                return loadImage(image, image.dataset.png, signal);
            }
            if (image.dataset.webp)
                return loadImage(image, image.dataset.webp, signal).catch (loadPNG);
            return loadPNG();
        })).then(function (loaded) {
            if (signal.aborted)
                return;
            loaded.forEach(function (image, index) {
                images[index].replaceWith(image);
            });
        }).catch (function (error) {
            batch.abort();
            throw error;
        });
    };
});
