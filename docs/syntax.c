#include <stdio.h>

#define LOP_IMPLEMENTATION
#include "../lop.h"

int get_problem_from_file(lop_problem *p, const char *file_path)
{
    char *file = read_entire_file(file_path);

    return 0;
}

int create_problem(lop_problem *p, const char *file_path)
{
    lop_pr_set(&p, "problem name", "problem description");

    lop_var v1 = {0}, v2 = {0};

    int err = 0;

    // var name needs be unique??
    err = lop_pr_var(&p, &v1, "var_name1", "var_key", LOP_VAR_TYPE_BIN); // maybe set var_key instead of asking for user
    err = lop_pr_var(&p, &v2, "var_name2", "var_key", LOP_VAR_TYPE_SCL); // scalar var

    /* Alternative
    lop_var *v1 = lop_pr_var(&p, "var_name1", "var_key", LOP_VAR_TYPE_BIN);
    lop_var *v2 = lop_pr_var(&p, "var_name2", "var_key", LOP_VAR_TYPE_SCL);
    */

    err = lop_pr_objf(&p, LOP_PR_MAX, 3 LOP_MULT &v1 LOP_PLUS 4 LOP_MULT &v2);

    err = lop_pr_cnst(&p, "cnst_name1", &v1 LOP_SUBT &v2 LOP_MULT LOP_MTOE 1);
    err = lop_pr_cnst(&p, "cnst_name2", &v1 LOP_PLUS 3 LOP_MULT &v2 LOP_MTOE 100);
    err = lop_pr_cnst(&p, "cnst_name2", 3 LOP_MULT &v1 LOP_SUBT &v2 LOP_EQ 1);

    err = lop_pr_extract(&p, *file_path);

    return 0;
}

int main(int argc, char **argv)
{
    char *pro_path = "./problem1.lop";
    char *sol_path = "./solution1.lops";

    lop_problem p = {0};
    if (!create_problem(&p, &pro_path, &sol_path)) exit(1);

    lop_sol s = {0};
    if(!lop_pr_solve(&p, &s, LOP_SL_METHOD_SIMPLEX)) exit(1);
    lop_sl_print(&s);
    if(!lop_sl_extract(&p, *sol_path)) exit(1);

    lop_pr_free(p);
    lop_sl_free(s);

    get_problem_from_file(&p, &pro_path);
    if(!lop_pr_solve(&p, &s, LOP_SL_METHOD_SIMPLEX)) exit(1);
    lop_sl_print(&s);
    if(!lop_sl_extract(&p, *sol_path)) exit(1);

    lop_pr_free(p);
    lop_sl_free(s);

    return 0;
}
