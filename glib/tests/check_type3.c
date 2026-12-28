/*
 * testing program for the characters of Type 3 fonts that show text
 */

#include <poppler.h>

#define BLACK 0x000000
#define RED 0xff0000
#define WHITE 0xffffff

/* Every page of the PDF shows "ab". The character a is a bar, some text
 * and another bar.
 */
typedef struct
{
    const char *name;
    int page;
    guint32 nested; /* color of the text shown by a */
    guint32 next; /* color of b, after a */
} Type3Test;

static const Type3Test tests[] = {
    { "/type3/same-font", 0, BLACK, BLACK },          { "/type3/itself", 1, WHITE, BLACK },     { "/type3/each-other", 2, BLACK, BLACK }, { "/type3/through-another-font", 3, BLACK, BLACK }, { "/type3/same-font-colors", 4, RED, RED },
    { "/type3/same-font-and-size", 5, BLACK, BLACK }, { "/type3/long-chain", 6, BLACK, BLACK },
};

static guint32 get_pixel(cairo_surface_t *surface, int x, int y)
{
    const unsigned char *row = cairo_image_surface_get_data(surface) + (gsize)y * cairo_image_surface_get_stride(surface);

    return ((const guint32 *)row)[x] & 0xffffff;
}

static void test_type3(gconstpointer data)
{
    const Type3Test *test = data;
    GFile *file = g_file_new_for_path(TESTDATADIR "/unittestcases/type3_nested_text.pdf");
    GError *error = NULL;
    PopplerDocument *doc;
    PopplerPage *page;
    cairo_surface_t *surface;
    cairo_t *cr;

    doc = poppler_document_new_from_gfile(file, NULL, NULL, &error);
    g_assert_no_error(error);
    page = poppler_document_get_page(doc, test->page);

    surface = cairo_image_surface_create(CAIRO_FORMAT_RGB24, 120, 60);
    cr = cairo_create(surface);
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_paint(cr);
    poppler_page_render(page, cr);
    g_assert_cmpint(cairo_status(cr), ==, CAIRO_STATUS_SUCCESS);
    cairo_destroy(cr);
    cairo_surface_flush(surface);

    g_assert_cmphex(get_pixel(surface, 14, 25), ==, BLACK);
    g_assert_cmphex(get_pixel(surface, 24, 25), ==, test->nested);
    g_assert_cmphex(get_pixel(surface, 46, 25), ==, BLACK);
    g_assert_cmphex(get_pixel(surface, 54, 40), ==, test->next);

    cairo_surface_destroy(surface);
    g_object_unref(page);
    g_object_unref(doc);
    g_object_unref(file);
}

int main(int argc, char *argv[])
{
    g_test_init(&argc, &argv, NULL);

    for (guint i = 0; i < G_N_ELEMENTS(tests); i++) {
        g_test_add_data_func(tests[i].name, &tests[i], test_type3);
    }

    return g_test_run();
}
