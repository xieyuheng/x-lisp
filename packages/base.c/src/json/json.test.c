#include "index.h"

static json_t *parse(region_t *region, const char *source) {
  return parse_json(region, source);
}

static char *write_to_string(region_t *region, const json_t *json) {
  buffer_t *buffer = make_buffer(region);
  write_json(buffer, json);
  return buffer_to_string(region, buffer);
}

int main(void) {
  region_t *region = make_region();

  {
    json_t *null_json = parse(region, "null");
    assert(is_null_json(null_json));
  }

  {
    json_t *true_json = parse(region, "true");
    assert(is_bool_json(true_json));
    assert(bool_json_value(true_json) == true);

    json_t *false_json = parse(region, "false");
    assert(is_bool_json(false_json));
    assert(bool_json_value(false_json) == false);
  }

  {
    const char *sources[] = {
      "0", "42", "-17", "3.14", "-0.5", "1e3", "1E-3",
    };
    double values[] = {
      0.0, 42.0, -17.0, 3.14, -0.5, 1000.0, 0.001,
    };
    size_t count = sizeof(sources) / sizeof(sources[0]);
    for (size_t i = 0; i < count; i++) {
      json_t *number_json = parse(region, sources[i]);
      assert(is_number_json(number_json));
      assert(number_json_value(number_json) == values[i]);
    }
  }

  {
    json_t *json = parse(region, "\"hello\"");
    assert(is_string_json(json));
    assert(string_equal(string_json_content(json), "hello"));
  }

  {
    json_t *json = parse(region, "\"\\\"quoted\\\"\"");
    assert(is_string_json(json));
    assert(string_equal(string_json_content(json), "\"quoted\""));
  }

  {
    json_t *json = parse(region, "\"a\\nb\\t\\r\"");
    assert(is_string_json(json));
    assert(string_equal(string_json_content(json), "a\nb\t\r"));
  }

  {
    json_t *json = parse(region, "[]");
    assert(is_array_json(json));
    assert(array_json_length(json) == 0);
  }

  {
    json_t *json = parse(region, "[1, 2, 3]");
    assert(is_array_json(json));
    assert(array_json_length(json) == 3);
    for (size_t i = 0; i < 3; i++) {
      assert(is_number_json(array_json_get(json, i)));
      assert(number_json_value(array_json_get(json, i)) == (double) (i + 1));
    }
  }

  {
    json_t *json = parse(region, "[[1, 2], [3, 4]]");
    assert(is_array_json(json));
    assert(array_json_length(json) == 2);
    assert(array_json_length(array_json_get(json, 0)) == 2);
    assert(array_json_length(array_json_get(json, 1)) == 2);
    assert(number_json_value(array_json_get(array_json_get(json, 0), 1)) == 2.0);
  }

  {
    json_t *json = parse(region, "{}");
    assert(is_object_json(json));
    assert(object_json_length(json) == 0);
  }

  {
    json_t *json = parse(region, "{\"x\": 1, \"y\": 2}");
    assert(is_object_json(json));
    assert(object_json_length(json) == 2);
    assert(string_equal(object_json_key_at(json, 0), "x"));
    assert(string_equal(object_json_key_at(json, 1), "y"));
    assert(number_json_value(object_json_value_at(json, 0)) == 1.0);
    assert(number_json_value(object_json_value_at(json, 1)) == 2.0);
    assert(number_json_value(object_json_get(json, "x")) == 1.0);
    assert(number_json_value(object_json_get(json, "y")) == 2.0);
    assert(object_json_get(json, "missing") == NULL);
  }

  {
    json_t *json = parse(region, "{\"x\": 1, \"y\": 2, \"x\": 3}");
    assert(object_json_length(json) == 2);
    assert(string_equal(object_json_key_at(json, 0), "x"));
    assert(number_json_value(object_json_value_at(json, 0)) == 3.0);
    assert(string_equal(object_json_key_at(json, 1), "y"));
    assert(number_json_value(object_json_value_at(json, 1)) == 2.0);
  }

  {
    json_t *json = parse(region, "{\"nested\": {\"key\": \"value\"}}");
    const json_t *nested = object_json_get(json, "nested");
    assert(is_object_json(nested));
    const json_t *value = object_json_get(nested, "key");
    assert(is_string_json(value));
    assert(string_equal(string_json_content(value), "value"));
  }

  {
    json_t *json = parse(region, " \n\t [1] \r\n");
    assert(is_array_json(json));
    assert(array_json_length(json) == 1);
  }

  {
    json_t *object = make_object_json(region);
    object_json_put(object, "name", make_string_json(region, "json"));
    object_json_put(object, "ok", make_bool_json(region, true));
    object_json_put(object, "empty", make_null_json(region));

    json_t *array = make_array_json(region);
    for (int i = 0; i < 10; i++) {
      array_json_push(array, make_number_json(region, (double) i));
    }
    object_json_put(object, "items", array);

    assert(is_object_json(object));
    assert(object_json_length(object) == 4);
    assert(string_equal(object_json_key_at(object, 0), "name"));
    assert(is_string_json(object_json_get(object, "name")));
    assert(string_equal(
      string_json_content(object_json_get(object, "name")),
      "json"
    ));
    assert(is_bool_json(object_json_get(object, "ok")));
    assert(bool_json_value(object_json_get(object, "ok")) == true);
    assert(is_null_json(object_json_get(object, "empty")));
    assert(is_array_json(object_json_get(object, "items")));
    assert(array_json_length(object_json_get(object, "items")) == 10);
    assert(number_json_value(
      array_json_get(object_json_get(object, "items"), 9)
    ) == 9.0);

    array_json_put(array, 0, make_string_json(region, "replaced"));
    assert(is_string_json(array_json_get(array, 0)));
    assert(string_equal(
      string_json_content(array_json_get(array, 0)),
      "replaced"
    ));

    object_json_put(object, "name", make_string_json(region, "updated"));
    assert(object_json_length(object) == 4);
    assert(string_equal(object_json_key_at(object, 0), "name"));
    assert(string_equal(
      string_json_content(object_json_get(object, "name")),
      "updated"
    ));
  }

  {
    region_t *source_region = make_region();
    char *source = string_copy(source_region, "{\"x\": 42}");
    json_t *json = parse_json(region, source);
    region_free(source_region);

    assert(is_object_json(json));
    assert(number_json_value(object_json_get(json, "x")) == 42.0);
  }

  {
    assert(string_equal(write_to_string(region, parse(region, "null")), "null"));
    assert(string_equal(write_to_string(region, parse(region, "true")), "true"));
    assert(string_equal(write_to_string(region, parse(region, "false")), "false"));
    assert(string_equal(write_to_string(region, parse(region, "42")), "42"));
    assert(string_equal(write_to_string(region, parse(region, "3.14")), "3.1400000000000001"));
  }

  {
    assert(string_equal(
      write_to_string(region, make_string_json(region, "hello")),
      "\"hello\""
    ));
    assert(string_equal(
      write_to_string(region, make_string_json(region, "a\"b")),
      "\"a\\\"b\""
    ));
    assert(string_equal(
      write_to_string(region, make_string_json(region, "a\\b")),
      "\"a\\\\b\""
    ));
    assert(string_equal(
      write_to_string(region, make_string_json(region, "a\nb\tc")),
      "\"a\\nb\\tc\""
    ));
    assert(string_equal(
      write_to_string(region, make_string_json(region, "\b\f\r")),
      "\"\\b\\f\\r\""
    ));
  }

  {
    assert(string_equal(
      write_to_string(region, parse(region, "[1, 2, 3]")),
      "[1, 2, 3]"
    ));
    assert(string_equal(
      write_to_string(region, parse(region, "{\"x\": 1, \"y\": 2}")),
      "{\"x\": 1, \"y\": 2}"
    ));
    assert(string_equal(
      write_to_string(region, parse(region, "[[1], [2, 3]]")),
      "[[1], [2, 3]]"
    ));
  }

  {
    json_t *object = make_object_json(region);
    object_json_put(object, "name", make_string_json(region, "json"));
    object_json_put(object, "ok", make_bool_json(region, true));
    object_json_put(object, "empty", make_null_json(region));

    json_t *array = make_array_json(region);
    array_json_push(array, make_number_json(region, 1));
    array_json_push(array, make_string_json(region, "two"));
    object_json_put(object, "items", array);

    char *text = write_to_string(region, object);
    assert(string_equal(
      text,
      "{\"name\": \"json\", \"ok\": true, \"empty\": null, "
      "\"items\": [1, \"two\"]}"
    ));

    json_t *parsed = parse(region, text);
    assert(is_object_json(parsed));
    assert(string_equal(
      string_json_content(object_json_get(parsed, "name")),
      "json"
    ));
    assert(bool_json_value(object_json_get(parsed, "ok")) == true);
    assert(is_null_json(object_json_get(parsed, "empty")));
    assert(array_json_length(object_json_get(parsed, "items")) == 2);
  }

  region_free(region);
  return 0;
}
