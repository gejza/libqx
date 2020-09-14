#include "cmdargs.h"
#include "parser.h"

namespace qx {
namespace cl {

CmdArgs::CmdArgs()
{

}

int CmdArgs::parse(const QStringList &args)
{
	int ci = 1;
	QStringList pa;
	while (ci < args.count()) {
		ci = Parser::parse(*this, args, ci);
		if (ci < args.count()) {
			pa << args.value(ci++);
		}
	}
	return 0;
}

int CmdArgs::process(const QStringList &args)
{
	return parse(args);
}

} // namespace cl
} // namespace qx
