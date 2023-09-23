#include "vm.h"

namespace qx {

void Runner::run(const QString &cmd)
{
	Tokenizer t;
	t.e = cmd;
	while (!t.isEmpty()) {
		if (t.isOp()) {

			char o = t.getOpt();
			if (o == ')') {
				while (!op.isEmpty() && op.top() != '(') {
					run(op.pop());
				}
				op.pop();
			}
			else {
				while (o != '(' && !op.isEmpty() && op.top() != '(' && isop(op.top()) >= isop(o)) {
					run(op.pop());
				}
				op.push(o);
			}
		}
		else {
			num.push(t.token());
			while (!op.isEmpty() && op.top() == '^') {
				run(op.pop());
			}
		}
	}
	while (!op.isEmpty()) {
		run(op.pop());
	}
}


} // namespace qx
