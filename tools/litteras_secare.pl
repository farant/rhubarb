#!/usr/bin/perl
# litteras_secare - ex fonte TrueType (glyf) fontem minorem facit qui
# solas litteras petitas tenet
#
# usus: perl tools/litteras_secare.pl FONS.ttf EXITUS.ttf LITTERAE...
#   LITTERAE: 41 aut 41-5A (sedecimales, Unicode)
#
# Formae, latitudines, lineae non mutantur: glyphi tantum renumerantur.
# GSUB, GPOS, nomina glyphorum omittuntur (fusura ea non legit).
# Littera quam fons non habet errorem facit, exitus non scribitur.
use strict;
use warnings;

my ($via, $exitus, @petita) = @ARGV;
die "usus: litteras_secare.pl FONS EXITUS LITTERAE...\n" if !@petita;
open my $f, "<:raw", $via or die "$via: $!\n";
my $d = do { local $/; <$f> };
close $f;

my %t;
for my $k (0 .. unpack("n", substr($d, 4, 2)) - 1) {
    my ($titulus, undef, $o, $l) = unpack("a4NNN",
        substr($d, 12 + 16 * $k, 16));
    $t{$titulus} = substr($d, $o, $l);
}
for (qw(head hhea maxp hmtx loca glyf cmap OS/2 name post)) {
    die "tabula $_ deest\n" if !defined $t{$_};
}

# cmap: omnes subtabulae formae 4 et 12
my %index;
for my $k (0 .. unpack("n", substr($t{cmap}, 2, 2)) - 1) {
    my ($pl, $cod, $o) = unpack("nnN", substr($t{cmap}, 4 + 8 * $k, 8));
    next if !($pl == 0 || ($pl == 3 && ($cod == 1 || $cod == 10)));
    my $s     = substr($t{cmap}, $o);
    my $forma = unpack("n", $s);
    if ($forma == 4) {
        my $n = unpack("n", substr($s, 6, 2)) / 2;
        for my $i (0 .. $n - 1) {
            my $fin   = unpack("n", substr($s, 14 + 2 * $i, 2));
            my $ini   = unpack("n", substr($s, 16 + 2 * ($n + $i), 2));
            my $delta = unpack("n", substr($s, 16 + 2 * (2 * $n + $i), 2));
            my $p     = 16 + 2 * (3 * $n + $i);
            my $r     = unpack("n", substr($s, $p, 2));
            for my $c ($ini .. $fin) {
                next if $c == 0xFFFF;
                my $g = $c;
                $g = unpack("n", substr($s, $p + $r + 2 * ($c - $ini), 2))
                    if $r;
                $g = ($g + $delta) & 0xFFFF if !$r || $g;
                $index{$c} //= $g if $g;
            }
        }
    } elsif ($forma == 12) {
        for my $i (0 .. unpack("N", substr($s, 12, 4)) - 1) {
            my ($ini, $fin, $g) = unpack("NNN", substr($s, 16 + 12 * $i, 12));
            $index{$_} //= $g + $_ - $ini for $ini .. $fin;
        }
    }
}

my %vult;
for (@petita) {
    my ($a, $b) = split /-/;
    $vult{$_} = 1 for hex($a) .. hex($b // $a);
}
my @litterae = sort { $a <=> $b } keys %vult;
my @desunt   = grep { !$index{$_} } @litterae;
die "fons non habet: " . join(" ", map { sprintf "%04X", $_ } @desunt) . "\n"
    if @desunt;
die "litterae ultra FFFF non sustinentur\n" if $litterae[-1] >= 0xFFFF;

# glyphi, cum partibus compositorum
my $longa = unpack("n", substr($t{head}, 50, 2));
my $glyphi = unpack("n", substr($t{maxp}, 4, 2));
my @loca = $longa ? unpack("N*", $t{loca})
    : map { 2 * $_ } unpack("n*", $t{loca});
sub glyphus { substr($t{glyf}, $loca[$_[0]], $loca[$_[0] + 1] - $loca[$_[0]]) }

# redde loca indicum partium in glypho composito
sub partes {
    my ($g) = @_;
    my @p;
    return @p if length($g) < 10 || unpack("n", $g) < 0x8000;
    my $o = 10;
    while (1) {
        my $signa = unpack("n", substr($g, $o, 2));
        push @p, $o + 2;
        $o += 4 + ($signa & 1 ? 4 : 2);
        $o += $signa & 8 ? 2 : $signa & 0x40 ? 4 : $signa & 0x80 ? 8 : 0;
        last if !($signa & 0x20);
    }
    return @p;
}

my %novus = (0 => 0);
my @ordo  = (0);
for (@litterae) {
    my $g = $index{$_};
    next if exists $novus{$g};
    $novus{$g} = @ordo;
    push @ordo, $g;
}
for (my $k = 0; $k < @ordo; $k++) {
    my $g = glyphus($ordo[$k]);
    for my $o (partes($g)) {
        my $p = unpack("n", substr($g, $o, 2));
        next if exists $novus{$p};
        $novus{$p} = @ordo;
        push @ordo, $p;
    }
}

my $metrica = unpack("n", substr($t{hhea}, 34, 2));
my ($glyf, $hmtx, @nova) = ("", "");
for my $v (@ordo) {
    my $g = glyphus($v);
    substr($g, $_, 2) = pack("n", $novus{unpack("n", substr($g, $_, 2))})
        for partes($g);
    $g .= "\0" x (-length($g) % 4);
    push @nova, length $glyf;
    $glyf .= $g;
    my $lat = $v < $metrica ? $v : $metrica - 1;
    my $lsb = $v < $metrica ? 4 * $v + 2 : 4 * $metrica + 2 * ($v - $metrica);
    $hmtx .= substr($t{hmtx}, 4 * $lat, 2) . substr($t{hmtx}, $lsb, 2);
}
push @nova, length $glyf;

# cmap nova: forma 4, segmentum quodque litterarum et glyphorum continuum
my @seg;
for my $c (@litterae) {
    my $g = $novus{$index{$c}};
    if (@seg && $seg[-1][1] == $c - 1
        && $seg[-1][2] + $c - $seg[-1][0] == $g) {
        $seg[-1][1] = $c;
    } else {
        push @seg, [$c, $c, $g];
    }
}
push @seg, [0xFFFF, 0xFFFF, 0];
my $n  = @seg;
my $es = 0;
$es++ while 2**($es + 1) <= $n;
my $sub = pack("n4", 2 * $n, 2 * 2**$es, $es, 2 * $n - 2 * 2**$es)
    . pack("n*", map { $_->[1] } @seg) . pack("n", 0)
    . pack("n*", map { $_->[0] } @seg)
    . pack("n*", map { $_->[0] == 0xFFFF ? 1 : ($_->[2] - $_->[0]) & 0xFFFF }
        @seg)
    . pack("n*", (0) x $n);
$sub = pack("n3", 4, 6 + length $sub, 0) . $sub;

my %e;
$e{$_} = $t{$_} for grep { defined $t{$_} }
    ("head", "hhea", "maxp", "OS/2", "name", "gasp", "prep", "fpgm", "cvt ");
$e{cmap} = pack("nnnnNnnN", 0, 2, 0, 3, 20, 3, 1, 20) . $sub;
$e{glyf} = $glyf;
$e{hmtx} = $hmtx;
$e{loca} = pack("N*", @nova);
$e{post} = pack("N", 0x00030000) . substr($t{post}, 4, 28);
substr($e{head}, 50, 2) = pack("n", 1);
substr($e{head}, 8, 4)  = pack("N", 0);
substr($e{hhea}, 34, 2) = pack("n", scalar @ordo);
substr($e{maxp}, 4, 2)  = pack("n", scalar @ordo);
substr($e{"OS/2"}, 64, 4) = pack("nn", $litterae[0], $litterae[-1]);

sub summa { my $s = 0; $s = ($s + $_) & 0xFFFFFFFF for unpack("N*", $_[0]); $s }
my @tituli = sort keys %e;
my $es2 = 0;
$es2++ while 2**($es2 + 1) <= @tituli;
my $caput = pack("Nnnnn", 0x00010000, scalar @tituli, 16 * 2**$es2, $es2,
    16 * @tituli - 16 * 2**$es2);
my ($corpus, $o, $locus) = ("", 12 + 16 * @tituli, 0);
for (@tituli) {
    my $x = $e{$_} . "\0" x (-length($e{$_}) % 4);
    $locus = $o + length $corpus if $_ eq "head";
    $caput .= pack("a4NNN", $_, summa($x), $o + length $corpus,
        length $e{$_});
    $corpus .= $x;
}
my $totum = $caput . $corpus;
substr($totum, $locus + 8, 4) =
    pack("N", (0xB1B0AFBA - summa($totum)) & 0xFFFFFFFF);
open my $x, ">:raw", $exitus or die "$exitus: $!\n";
print $x $totum;
close $x or die "$exitus: $!\n";
printf "%s: %d litterae, %d glyphi, %d octeti\n", $exitus,
    scalar @litterae, scalar @ordo, length $totum;
