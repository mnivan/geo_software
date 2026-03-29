#pragma once

#include <iostream>

#include <QtCore/QObject>
#include <QtWidgets/QLabel>

#include <nodes/QDataModelRegistry>
#include <nodes/QNodeDataModel>

#include "PixmapData.hpp"

using Qt::PortType;
using Qt::PortIndex;
using Qt::QtNodeData;
using Qt::NodeDataType;
using Qt::QtNodeDataModel;
using Qt::NodeValidationState;

/// The model dictates the number of inputs and outputs for the Node.
/// In this example it has no logic.
class ImageLoaderModel : public QtNodeDataModel
{
  Q_OBJECT

public:
  ImageLoaderModel();

  virtual
  ~ImageLoaderModel() {}

public:

  QString
  caption() const override
  { return QString("Image Source"); }

  QString
  name() const override { return QString("ImageLoaderModel"); }

public:

  virtual QString
  modelName() const
  { return QString("Source Image"); }

  unsigned int
  nPorts(PortType portType) const override;

  NodeDataType
  dataType(PortType portType, PortIndex portIndex) const override;

  std::shared_ptr<QtNodeData>
  outData(PortIndex port) override;

  void
  setInData(std::shared_ptr<QtNodeData>, int) override
  { }

  QWidget *
  embeddedWidget() override { return _label; }

  bool
  resizable() const override { return true; }

protected:

  bool
  eventFilter(QObject *object, QEvent *event) override;

private:

  QLabel * _label;

  QPixmap _pixmap;
};
