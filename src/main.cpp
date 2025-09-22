#include <QApplication>
#include <QCoreApplication>
#include <QSurfaceFormat>

#include "controller/controller.h"
#include "view/view.h"

using namespace s21;

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  QCoreApplication::setOrganizationName("S21");
  QCoreApplication::setApplicationName("3DViewer v2.0");

  View view;
  Controller controller(&view);
  view.show();

  return app.exec();
}