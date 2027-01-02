# PipeLang.Learning

Version 0.1.0 provides bounded binary counts and smoothed estimates. A consumer owns feature extraction,
admission, partitioning, deduplication and proof of disjoint shards. Merge
only known outcomes within a category. Omit unknown outcomes.
The 200,000 observation limit keeps integer basis-point arithmetic bounded.
An empty category has no prediction. The smoothed frequency is an estimate,
with no guarantee of calibration under distribution shift.

Import PipeLang.Learning and call Rates.Estimate(BinaryRate(2, 3)) for 6000
basis points. Build tests/RateCases.pipe against a locally packed descriptor
and run LearningTests.RateCases.Run. No network, provider or model files.
