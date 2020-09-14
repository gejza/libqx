#include "parser.h"
#include "../utils.h"
#include "optionsdescription.h"
#include "option.h"

namespace qx {
namespace cl {

Parser::Parser(const QStringList &opts)
{

}

int Parser::parse(OptionsDescription &desc, const QStringList &opts, int from)
{
	while (from < opts.count()) {
		QString argument = opts.value(from);
		if (argument.startsWith(qsl("--"))) {
			if (argument.length() > 2) {
				int assign_pos = argument.indexOf('=', 2);
				QString optionName = argument.mid(2, assign_pos >= 0 ? assign_pos-2 : -1);
				auto *opt = desc.findOption(optionName);
				if (opt) {
					if (assign_pos != -1) {
						if (opt->isNoValue()) {
							throw std::logic_error(tr("Unexpected value after '%1'.").arg(argument.left(assign_pos)).toStdString());
						}
						else {
							opt->setValue(argument.mid(assign_pos+1));
						}
					}
					else {
						if (opt->isReqValue()) {
							throw std::logic_error(tr("Missing value after '%1'.").arg(argument).toStdString());
						}
						else {
							opt->parsed();
						}
					}
				}
				else {
					throw std::logic_error(tr("Unknown option '%1'.").arg(optionName).toStdString());
				}
				++from;
			} else {
				return ++from;
			}
		}
		else if (argument.startsWith('-')) {
			if (argument.size() == 1) { // single dash ("stdin")
				return from;
			}
			for (int pos = 1 ; pos < argument.size(); ++pos) {
				QString optionName = argument.mid(pos, 1);
				cl::Option *opt = desc.findOption(optionName);
				if (opt) {
					opt->parsed();
				}
				else {
					throw std::logic_error(tr("Unknown option '%1'.").arg(optionName).toStdString());
				}
			}
			from++;
		}
		else {
			return from;
		}
	}
	return from;
}

} // namespace cl
} // namespace qx
