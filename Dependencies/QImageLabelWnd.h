#pragma once

#include <QtWidgets/QLabel>
#include<SciData.h>
#include <SciImageWnd.h>

using namespace SCIMV;


class QImageLabelWnd : public QLabel
{
	Q_OBJECT

public:
	QImageLabelWnd(QWidget *parent = Q_NULLPTR);
	~QImageLabelWnd();

	void resizeEvent(QResizeEvent *event);
	void GetImg(long long wndHandle, SciImage* image);
	long long imgWndID;   

protected:
	virtual bool nativeEvent(const QByteArray &eventType, void *message, long *result);

signals:
	void custom_shape_changed(long long wParam, long long lParam);
	void mouseBottonDown();
	void wndClicked();

};