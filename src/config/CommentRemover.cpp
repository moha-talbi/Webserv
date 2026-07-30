#include "CommentRemover.hpp"
#include <string>

void CommentRemover::remove_comment(std::string& line)
{
    size_t comment_pos = 0;
    comment_pos  = line.find("#");
    if (comment_pos != std::string::npos)
        line.erase(comment_pos);
}
