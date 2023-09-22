#include <QtTest>

#include <qx/io/lineblock.h>
#include <qx/io/printout.h>
#include <qx/string.h>

class tst_LineBlock : public QObject
{
	Q_OBJECT

public:
	tst_LineBlock();
	~tst_LineBlock();

private slots:
	void test_string();
	void test_lineformater();
	void test_perf();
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
	qx::io::PrintOut::global().writeToOutLn(qx::io::PrintOut::Channel::StdOut, n);
	n = bl.toString(qx::io::LineBlock::RenderFormat::AnsiEscape, tw, qx::io::LineBlock::RenderOptions());
	qx::io::PrintOut::global().writeToOutLn(qx::io::PrintOut::Channel::StdOut, n);
	//qInfo() << n;
	//QCOMPARE(n.size(), 6);
}

void tst_LineBlock::test_perf()
{
	QBENCHMARK {
		qx::io::LineBlockList lb;
		lb.addString("stat").setBackgroundColor(Qt::green).setMargin(2);
        lb.addString(qx::string::msecsToString(120)).setMargin(2);
		for (int i=0;i < 20;++i) {
			auto lb1 = lb.addList();
			lb1.addString(QString(" %1 ").arg(10)).setMargin(2);
			lb1.addString(QString("[%1/%2]").arg(11111).arg(222222)).setMargin(2);
		}
        lb.addString(QString(" %1 ").arg(qx::string::msecsToString(123456))).setMargin(2);
		lb.addProgress(23, 178, 0).setMargin(1);
		//QString s = lb.toString(qx::io::LineBlock::RenderFormat::AnsiEscape, 110, qx::io::LineBlock::RenderOptions());
	}
}

QTEST_APPLESS_MAIN(tst_LineBlock)

#include "tst_lineblock.moc"
