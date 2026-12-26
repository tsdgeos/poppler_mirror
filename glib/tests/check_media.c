/*
 * testing program for the media of rendition actions
 */

#include <poppler.h>

typedef struct
{
    const char *name;
    int page;
    const char *filename; /* NULL if the action has no media */
} MediaTest;

static const MediaTest tests[] = {
    { "/media/filename", 0, "clip.mp4" }, { "/media/play-parameters-only", 1, NULL }, { "/media/clip-section", 2, NULL }, { "/media/invalid-clip-data", 3, NULL }, { "/media/empty", 4, NULL },
};

static void test_media(gconstpointer data)
{
    const MediaTest *test = data;
    GFile *file = g_file_new_for_path(TESTDATADIR "/unittestcases/rendition_without_media.pdf");
    GError *error = NULL;
    PopplerDocument *doc;
    PopplerPage *page;
    GList *annots;
    PopplerAnnotMapping *mapping;
    PopplerAction *action;

    doc = poppler_document_new_from_gfile(file, NULL, NULL, &error);
    g_assert_no_error(error);
    page = poppler_document_get_page(doc, test->page);

    annots = poppler_page_get_annot_mapping(page);
    g_assert_cmpuint(g_list_length(annots), ==, 1);
    mapping = annots->data;
    g_assert_true(POPPLER_IS_ANNOT_SCREEN(mapping->annot));

    action = poppler_annot_screen_get_action(POPPLER_ANNOT_SCREEN(mapping->annot));
    g_assert_nonnull(action);
    g_assert_cmpint(action->type, ==, POPPLER_ACTION_RENDITION);
    if (test->filename) {
        g_assert_nonnull(action->rendition.media);
        g_assert_false(poppler_media_is_embedded(action->rendition.media));
        g_assert_cmpstr(poppler_media_get_filename(action->rendition.media), ==, test->filename);
    } else {
        g_assert_null(action->rendition.media);
    }

    poppler_page_free_annot_mapping(annots);
    g_object_unref(page);
    g_object_unref(doc);
    g_object_unref(file);
}

int main(int argc, char *argv[])
{
    g_test_init(&argc, &argv, NULL);

    for (guint i = 0; i < G_N_ELEMENTS(tests); i++) {
        g_test_add_data_func(tests[i].name, &tests[i], test_media);
    }

    return g_test_run();
}
