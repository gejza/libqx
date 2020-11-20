#include <QtTest>

#include <qx/io/lineblock.h>
#include <qx/io/printout.h>

class tst_LineBlock : public QObject
{
	Q_OBJECT

public:
	tst_LineBlock();
	~tst_LineBlock();

private slots:
	void test_string();
	void test_lineformater();
};

tst_LineBlock::tst_LineBlock()
{

}

tst_LineBlock::~tst_LineBlock()
{

}

void tst_LineBlock::test_string()
{
	qx::io::LineBlockString lbs;
	//lbs.

}

void tst_LineBlock::test_lineformater()
{
	qx::io::LineBlockList bl;
	bl.addString("|I|").setForegroundColor(Qt::cyan).setMargin(2);
	bl.addProgress(23,56,0);
	bl.addString("mag").setBackgroundColor(Qt::magenta).setMargin(5);
	int tw = qx::io::PrintOut::global().terminalWidth(qx::io::PrintOut::Channel::StdOut);
	qInfo() << "Term width" << tw;
	QString n = bl.toString(qx::io::LineBlock::RenderFormat::Plain, tw, qx::io::LineBlock::RenderOptions());
	qx::io::PrintOut::global().writeToStdOutLn(qx::io::PrintOut::Channel::StdOut, n);
	n = bl.toString(qx::io::LineBlock::RenderFormat::AnsiEscape, tw, qx::io::LineBlock::RenderOptions());
	qx::io::PrintOut::global().writeToStdOutLn(qx::io::PrintOut::Channel::StdOut, n);
	//qInfo() << n;
	//QCOMPARE(n.size(), 6);
}

QTEST_APPLESS_MAIN(tst_LineBlock)

#include "tst_lineblock.moc"
