#ifndef QX_TYPES_H
#define QX_TYPES_H


namespace qx {

class NonCopyable
{
public:
    NonCopyable (const NonCopyable &) = delete;
    NonCopyable & operator = (const NonCopyable &) = delete;

protected:
    NonCopyable () = default;
    ~NonCopyable () = default; /// Protected non-virtual destructor
};

}

#endif // QX_TYPES_H
