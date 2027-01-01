# Your Quill

Your Quill is about world building for stories, universes, D&D campaigns, or even trying to keep track of who's who in Game of Thrones.   Your Quill will be a collection of tools to assist the author/creator in developing their world.

**Data resides with the USER** is an important mantra in this development, thus the user controls any "cloud".

[Start your first workspace on Linux](QuickStart.md) with the example project and web server.

## Additional Information

### Building

Your Quill uses CMake for build management and C++26<sup>1</sup> as the language standard.  On Linux, the build type is determined based on the final directory name (ie build/Debug vs build/Release).  

### Contributing

### Dependencies

* C++ 26 compiler
* Intel TBB (thread building blocks)
* Graphviz
* Log4Cpp
* Curl
* Perl
* Latest web browser, javascript enabled.
* ArgoUML &mdash; For offline UML documentation
* RapidXML &mdash; as submodule
* ASIO (non-boost) &mdash; as submodule
* Boost-ext UT &mdash; as submoule
* NLohmann JSON &mdash; as submodule
* Sqlite3
* Imagemagick &mdash;
* GLM

Future dependencies....
* Libzip &mdash; (pending)

## Known Bugs
*   Qt WebEngine may crash with a complaint about GBM.  If so
    `setenv QTWEBENGINE_FORCE_USE_GBM 0` (or similar for your shell) should fix it

## Footnotes
<sup>1</sup>Latest C++ standard; this will be bumped when new ones are released.
