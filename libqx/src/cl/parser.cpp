#include "parser.h"
#include "../utils.h"
#include "optionsdescription.h"
#include "option.h"

namespace qx {
namespace cl {

#define qsltr qsl

QStringList parse_cmdl(OptionsDescription &desc, ParseMode mode, const QStringList &opts)
{
	QStringList ret;
	int ci = 1;
	while (ci < opts.count()) {
		QString argument = opts.value(ci++);
		if (argument.startsWith(qsl("--"))) {
			if (argument.length() > 2) {
				int assign_pos = argument.indexOf('=', 2);
				QString optionName = argument.mid(2, assign_pos >= 0 ? assign_pos-2 : -1);
				auto *opt = desc.findOption(optionName);
				if (opt) {
					if (assign_pos != -1) {
						if (opt->isNoValue()) {
							throw std::logic_error(qsltr("Unexpected value after '%1'.").arg(argument.left(assign_pos)).toStdString());
						}
						else {
							opt->setValue(argument.mid(assign_pos+1));
						}
					}
					else {
						if (opt->isReqValue()) {
							throw std::logic_error(qsltr("Missing value after '%1'.").arg(argument).toStdString());
						}
						else {
							opt->parsed();
						}
					}
				}
				else {
					throw std::logic_error(qsltr("Unknown option '%1'.").arg(optionName).toStdString());
				}
			} else {
				ret.append(opts.mid(ci-1));
				break;
			}
		}
		else if (argument.startsWith('-') && argument.size() > 1) {
			for (int pos = 1 ; pos < argument.size(); ++pos) {
				QString optionName = argument.mid(pos, 1);
				cl::Option *opt = desc.findOption(optionName);
				if (opt) {
					opt->parsed();
				}
				else {
					throw std::logic_error(qsltr("Unknown option '%1'.").arg(optionName).toStdString());
				}
			}
		}
		else {
			ret << argument;
			if (mode == ParseMode::GlobalOpts) {
				ret.append(opts.mid(ci));
				break;
			}
		}
	}
	return ret;
}

} // namespace cl
} // namespace qx
