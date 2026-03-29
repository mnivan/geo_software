#pragma once

#include <nodes/QNodeDataModel>

using Qt::NodeDataType;
using Qt::QtNodeData;

/// The class can potentially incapsulate any user data which
/// need to be transferred within the Node Editor graph
class DecimalData : public QtNodeData
{
public:

  DecimalData()
    : _number(0.0)
  {}

  DecimalData(double const number)
    : _number(number)
  {}

  NodeDataType type() const override
  {
    return NodeDataType {"decimal",
                         "Decimal",
						 Qt::PortShape::Bullet};
  }

  double number() const
  { return _number; }

  QString numberAsText() const
  { return QString::number(_number, 'f'); }

private:

  double _number;
};
