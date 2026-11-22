#include <stdio.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s file.xml\n", argv[0]);
        return 1;
    }

    xmlDocPtr doc = xmlReadFile(argv[1], NULL, 0);
    if (!doc) {
        fprintf(stderr, "Could not parse %s\n", argv[1]);
        return 1;
    }

    xmlXPathContextPtr ctx = xmlXPathNewContext(doc);
    xmlXPathObjectPtr res = xmlXPathEvalExpression((const xmlChar *)"//book/title", ctx);

    if (res && res->nodesetval) {
        for (int i = 0; i < res->nodesetval->nodeNr; i++) {
            xmlChar *title = xmlNodeGetContent(res->nodesetval->nodeTab[i]);
            printf("%s\n", title);
            xmlFree(title);
        }
    }

    xmlXPathFreeObject(res);
    xmlXPathFreeContext(ctx);
    xmlFreeDoc(doc);
    xmlCleanupParser();
    return 0;
}
