#ifndef WORDCLOCK_GUI_H
#define WORDCLOCK_GUI_H

class Gui {
  static String pad(int value);
  static String htmlOption(const String& label, const String& value, const String& store);
  static String brightnessOptions(double store, double max);
  static String getTimeForm();
  static String createStyleSheet();
  static String createNav();
  static String createScript();
  static String createColorSection();
  static String createTimeSection();
  static String createDndSection();
  static String createWifiSection();
  static String createFooter();

  public:
    static void index(void (*send)(const String& part));
    static String powerHint();
};
#endif
