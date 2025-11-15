InfoWatch
=========

Now, 10 years later, and in light of Pebble's rebirth (thanks to Eric Migicovsky), I am releasing the source code for my [InfoWatch watchface](https://www.mobile-to-go.de/index.php?id=75) as open source.

The watchface can be downloaded from the [Pebble repository](https://store-beta.rebble.io/app/52ff653c57610081c7000088).

This repository contains the watchface source code and resources. The only things missing are the PebbleKit JavaScript component of the watchface and the web server-based configuration interface.

The implementation is based on a custom, highly flexible library that was used in every watch face. This library allows data to be displayed in tabular form or as graphs. Due to limited memory resources, much of the development was done using low-level drawing routines optimized for reuse.
