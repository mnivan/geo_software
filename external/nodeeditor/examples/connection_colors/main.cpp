#include <QtWidgets/QApplication>

#include <nodes/QNodeData>
#include <nodes/QFlowScene>
#include <nodes/QFlowView>
#include <nodes/QDataModelRegistry>
#include <nodes/QStyle>

#include "models.hpp"

using Qt::QtDataModelRegistry;
using Qt::QtFlowScene;
using Qt::QtFlowView;
using Qt::ConnectionStyle;

static std::shared_ptr<QtDataModelRegistry>
registerDataModels()
{
  auto ret = std::make_shared<QtDataModelRegistry>();

  ret->registerModel<NaiveDataModel>();

  /*
     We could have more models registered.
     All of them become items in the context meny of the scene.

     ret->registerModel<AnotherDataModel>();
     ret->registerModel<OneMoreDataModel>();

   */

  return ret;
}


static
void
setStyle()
{
  ConnectionStyle::setConnectionStyle(
    R"(
  {
    "ConnectionStyle": {
      "UseDataDefinedColors": true
    }
  }
  )");
}


//------------------------------------------------------------------------------

int
main(int argc, char* argv[])
{
  QApplication app(argc, argv);

  setStyle();

  QtFlowScene scene(registerDataModels());

  QtFlowView view(&scene);

  view.setWindowTitle("QtNode-based flow editor");
  view.resize(800, 600);
  view.show();

  return app.exec();
}
