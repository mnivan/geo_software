#pragma once

#include <QtCore/QObject>
#include <QtWidgets/QLineEdit>

#include "TextData.hpp"

#include <nodes/QNodeDataModel>

#include <iostream>

using Qt::PortType;
using Qt::PortIndex;
using Qt::QtNodeData;
using Qt::QtNodeDataModel;

/// The model dictates the number of inputs and outputs for the Node.
/// In this example it has no logic.
class TextSourceDataModel : public QtNodeDataModel
{
  Q_OBJECT

public:
  TextSourceDataModel();

  virtual
  ~TextSourceDataModel() {}

public:

  QString
  caption() const override
  { return QString("Text Source"); }

  bool
  captionVisible() const override { return false; }

  static QString
  Name()
  { return QString("TextSourceDataModel"); }

  QString
  name() const override
  { return TextSourceDataModel::Name(); }

public:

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
  embeddedWidget() override { return _lineEdit; }

private Q_SLOTS:

  void
  onTextEdited(QString const &string);

private:

  QLineEdit * _lineEdit;
};
