// Set src only once on the success path. Keep the same DOM image on retry.
define(function () {
    "use strict";

    function loadImage(image, url)
    {
        return new Promise(function (resolve, reject) {
            image.onerror = function () {
                reject(new Error("Cannot load " + url));
            };
            image.onload = resolve;
            image.src = url;
        }).then(function () {
            if (image.decode)
                return image.decode();
        }).then(function () {
            if (!image.naturalWidth || !image.naturalHeight ||
                (+image.dataset.width && image.naturalWidth !== +image.dataset.width) ||
                (+image.dataset.height && image.naturalHeight !== +image.dataset.height))
            {
                throw new Error("Invalid atlas size for " + url);
            }
        });
    }

    return function (images) {
        return Promise.all(Array.prototype.map.call(images, function (image) {
            function loadPNG() {
                return loadImage(image, image.dataset.png);
            }
            if (image.dataset.webp)
                return loadImage(image, image.dataset.webp).catch(loadPNG);
            return loadPNG();
        }));
    };
});
