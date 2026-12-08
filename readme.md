# ObjectFindTool
qt widget's object name find tool

![image](https://github.com/daonvshu/ObjectFindTool/blob/main/screenshot/p0.gif?raw=true)
## How to use
Header-only: include `src/objectfindtool.h` (or link the `objectfindtool` CMake `INTERFACE` target) and replace `QApplication` with `ObjectFinderApplication`:
```cpp
#ifdef QT_DEBUG
#include "src/objectfindtool.h"
#endif

#include "test/widget.h"

int main(int argc, char* argv[]) {
#ifdef QT_DEBUG
    ObjectFinderApplication a(argc, argv);
#else
    QApplication a(argc, argv);
#endif

    MyWidget w;
    w.show();

    return a.exec();
}
```
- press key `F2(default)` to display current focus widget's object name, class name, and geometry (configurable via constructor or `setShortcut(QKeySequence)`).
- press `Ctrl+C` to copy current focus widget's object name.
- press and hold the key `Alt` to show the relative position to another widget.
- press `Shift(default)` to switch the current target to its parent layout or widget (configurable via `setParentShortcut(QKeySequence)`).
