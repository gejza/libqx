#ifndef QX_CODE_CODEHIGHLIGHTER_H
#define QX_CODE_CODEHIGHLIGHTER_H

#include "../libqxwidgets_global.h"

#include <QSyntaxHighlighter>
#include <QTextCharFormat>
#include <QRegularExpression>

QT_FORWARD_DECLARE_CLASS(QTextDocument)

namespace qx {
namespace code {

class LIBQXWIDGETS_EXPORT SourceHighliter : public QSyntaxHighlighter
{
    Q_OBJECT
    using Super = QSyntaxHighlighter;
public:

    explicit SourceHighliter(QTextDocument *doc);

    //languages
    /*********
     * When adding a language make sure that its value is a multiple of 2
     * This is because we use the next number as comment for that language
     * In case the language doesn't support multiline comments in the traditional C++
     * sense, leave the next value empty. Otherwise mark the next value as comment for
     * that language.
     * e.g
     * CodeCpp = 200
     * CodeCppComment = 201
     */
    enum Language {
        //languages
        CodeCpp = 200,
        CodeCppComment = 201,
        CodeJs = 202,
        CodeJsComment = 203,
        CodeBash = 206,
        CodeSQL = 224,
        CodeJSON = 226,
        CodeXML = 228,
        CodeYAML = 234,
        CodeINI = 236,
    };
    Q_ENUM(Language)

    enum Token {
        CodeBlock,
        CodeKeyWord,
        CodeString,
        CodeComment,
        CodeType,
        CodeOther,
        CodeNumLiteral,
        CodeBuiltIn,
    };
    Q_ENUM(Token)

    void setCurrentLanguage(Language language);
    Q_REQUIRED_RESULT Language currentLanguage();

protected:
    void highlightBlock(const QString &text) override;

private:
    void highlightSyntax(const QString &text);
    Q_REQUIRED_RESULT int highlightNumericLiterals(const QString &text, int i);
    Q_REQUIRED_RESULT int highlightStringLiterals(const QChar strType, const QString &text, int i);

    /**
     * @brief returns true if c is octal
     * @param c the char being checked
     * @returns true if the number is octal, false otherwise
     */
    Q_REQUIRED_RESULT static constexpr inline bool isOctal(const char c) {
        return (c >= '0' && c <= '7');
    }

    /**
     * @brief returns true if c is hex
     * @param c the char being checked
     * @returns true if the number is hex, false otherwise
     */
    Q_REQUIRED_RESULT static constexpr inline bool isHex(const char c) {
        return (
            (c >= '0' && c <= '9') ||
            (c >= 'a' && c <= 'f') ||
            (c >= 'A' && c <= 'F')
            );
    }

    void cssHighlighter(const QString &text);
    void ymlHighlighter(const QString &text);
    void xmlHighlighter(const QString &text);
    void initFormats();

    static inline QStringView strMidRef(const QString& str, qsizetype position, qsizetype n = -1)
    {
        return QStringView(str).mid(position, n);
    }

    QHash<Token, QTextCharFormat> _formats;
    Language _language;
};

} // namespace code
} // namespace qx

#endif // QX_CODE_CODEHIGHLIGHTER_H
