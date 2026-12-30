package main

import (
	"bytes"
	"strings"
	"testing"
	"time"
)

func TestParseFirmwareName(t *testing.T) {
	img, ok := parseFirmwareName("controller_v2_1_12.hex")
	if !ok {
		t.Fatal("expected a match")
	}
	if img.Module != "controller" || img.Hardware != "2.1" || img.Version != "2.1.12" {
		t.Fatalf("parsed %+v", img)
	}
	if img.Protocol != "arduino" || img.Baud != 115200 || img.MCU != "atmega328p" {
		t.Fatalf("defaults %+v", img)
	}
	if _, ok := parseFirmwareName("firmware.hex"); ok {
		t.Fatal("generic firmware.hex must not match")
	}
	bin, ok := parseFirmwareName("wifi_v3_0_0.bin")
	if !ok || bin.Protocol != "esptool" {
		t.Fatalf("bin image %+v ok=%v", bin, ok)
	}
	if err := bin.flashable(); err == nil {
		t.Fatal("ESP32 image must not be offered for FTDI")
	}
}

func TestSelectHighestPatch(t *testing.T) {
	images := []Image{
		mustImage("controller_v2_0_0.hex"),
		mustImage("controller_v2_1_0.hex"),
		mustImage("controller_v2_1_12.hex"),
		mustImage("switch_v2_1_0.hex"),
	}
	got, err := Select(images, "controller", "2.1")
	if err != nil {
		t.Fatal(err)
	}
	if got.File != "controller_v2_1_12.hex" {
		t.Fatalf("got %s", got.File)
	}
	exact, err := Select(images, "Controller", "2.1.0")
	if err != nil {
		t.Fatal(err)
	}
	if exact.File != "controller_v2_1_0.hex" {
		t.Fatalf("got %s", exact.File)
	}
	if _, err := Select(images, "sensor", "2.1"); err == nil {
		t.Fatal("missing module should fail")
	}
}

func TestChooseNewestRelease(t *testing.T) {
	older := Release{
		Tag:         "controller",
		PublishedAt: time.Date(2026, 10, 13, 0, 0, 0, 0, time.UTC),
		Images:      []Image{mustImage("controller_v2_1_0.hex")},
	}
	newer := Release{
		Tag:         "switch",
		PublishedAt: time.Date(2026, 10, 14, 0, 0, 0, 0, time.UTC),
		Images:      []Image{mustImage("switch_v2_1_3.hex")},
	}
	rel, img, err := Choose([]Release{newer, older}, "controller", "2.1")
	if err != nil {
		t.Fatal(err)
	}
	if rel.Tag != "controller" || img.Version != "2.1.0" {
		t.Fatalf("got %s %s", rel.Tag, img.Version)
	}
}

func TestManifestRoundTrip(t *testing.T) {
	src := mustImage("vehicle_v2_1_12.hex")
	src.SHA256 = "abc"
	var buf bytes.Buffer
	if err := writeManifest(&buf, []Image{src}); err != nil {
		t.Fatal(err)
	}
	got, err := readManifest(&buf)
	if err != nil {
		t.Fatal(err)
	}
	if len(got) != 1 || got[0].File != src.File || got[0].Version != "2.1.12" || got[0].SHA256 != "abc" {
		t.Fatalf("got %+v", got)
	}
}

func TestManifestRejectsMismatch(t *testing.T) {
	body := `{"modules":[{"module":"switch","hardware":"2.1","version":"2.1.0","file":"controller_v2_1_0.hex"}]}`
	if _, err := readManifest(strings.NewReader(body)); err == nil {
		t.Fatal("expected mismatch")
	}
}

func TestParseRepo(t *testing.T) {
	for _, in := range []string{
		"loco-can/loco-can-software",
		"https://github.com/loco-can/loco-can-software",
		"https://github.com/loco-can/loco-can-software.git",
	} {
		got, err := parseRepo(in)
		if err != nil || got != "loco-can/loco-can-software" {
			t.Fatalf("%s -> %s %v", in, got, err)
		}
	}
}

func TestNormalizeDigest(t *testing.T) {
	if normalizeSHA256("sha256:ABC") != "abc" {
		t.Fatal(normalizeSHA256("sha256:ABC"))
	}
}

func mustImage(name string) Image {
	img, ok := parseFirmwareName(name)
	if !ok {
		panic(name)
	}
	return img
}

func TestIndependentVersions(t *testing.T) {
	info, ok := parseIdentifyLine("LOCO type=vehicle ver=3.4.2 id=0x20 can=1 hw=2.1")
	if !ok || info.Hardware != "2.1" || info.Version != "3.4.2" {
		t.Fatalf("probe %+v", info)
	}
	images := []Image{
		mustImage("vehicle_hw2_2_v9_0_0.hex"),
		mustImage("vehicle_hw2_1_v3_4_99.hex"),
		mustImage("vehicle_hw2_1_v4_0_0.hex"),
		mustImage("vehicle_v2_1_12.hex"),
	}
	got, err := Select(images, "vehicle", "2.1")
	if err != nil || got.File != images[2].File {
		t.Fatalf("select %+v %v", got, err)
	}
	if got, ok := matchProbedImage(images, info); !ok || got.File != images[2].File {
		t.Fatalf("probe match %+v", got)
	}
	if _, ok := matchProbedImage([]Image{images[0], images[3]}, info); ok {
		t.Fatal("wrong hardware or older software selected")
	}
	for _, board := range []string{"2.1", "2.2"} {
		doc := `{"modules":[{"file":"vehicle_hw2_1_v3_4_2.hex","hardware":"` + board + `","version":"3.4.2"}]}`
		if _, err := readManifest(strings.NewReader(doc)); (err == nil) != (board == "2.1") {
			t.Fatalf("manifest hardware %s: %v", board, err)
		}
	}
	legacy, ok := parseIdentifyLine("LOCO type=vehicle ver=2.1.12 id=0x20 can=0")
	if !ok || legacy.Hardware != "2.1" {
		t.Fatalf("legacy %+v", legacy)
	}
}

func TestVersionMigration(t *testing.T) {
	old := mustImage("switch_v2_1_12.hex")
	current := mustImage("switch_hw2_1_v0_9_0.hex")
	board, _ := parseIdentifyLine("LOCO type=switch ver=2.1.12 id=0x30 can=1")
	for _, images := range [][]Image{{old, current}, {current, old}} {
		if got, ok := matchProbedImage(images, board); !ok || got.File != current.File {
			t.Fatalf("migration %+v", got)
		}
		if got, err := Select(images, "switch", "2.1"); err != nil || got.File != current.File {
			t.Fatalf("mixed release %+v %v", got, err)
		}
	}
	board, _ = parseIdentifyLine("LOCO type=switch ver=0.9.0 id=0x30 can=1 hw=2.1")
	if _, ok := matchProbedImage([]Image{old, mustImage("switch_hw2_1_v0_8_9.hex")}, board); ok {
		t.Fatal("automatic downgrade after migration")
	}
}
