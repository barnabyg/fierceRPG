# Daylight and controls on the same walk

Windows Development build `9438419` combines #113 and #128. Both packaged routes and the uninterrupted [journey review](../journey-review/README.md) passed. Both passes matched the 16 baseline camera poses exactly at 2560 × 1440 on the same PC and Epic settings.

| View | Evening | Daylight | What to look for |
| --- | --- | --- | --- |
| Road | [Before](../journey-review/Clean-Road.jpg) | [After](Clean-Road.jpg) | The pale peaks separate from the firs. The straight strip left of the arch is more obvious against this sky. |
| Smithy | [Before](../journey-review/Clean-Smithy.jpg) | [After](Clean-Smithy.jpg) | The wood grain shows under the eaves, though the iron remains dark. |
| Camp | [Before](../journey-review/Clean-Arrival.jpg) | [After](Clean-Arrival.jpg) | Warm fire and the cool shaft still frame the approach. |
| Climb | [Before](../journey-review/Clean-Climb.jpg) | [After](Clean-Climb.jpg) | The opening still washes out the sign and trees. See #116. |
| Home | [Before](../journey-review/Home.jpg) | [After](Home.jpg) | Compare the compact objective and Esc hint with the [clear view](Clean-Home.jpg). |

The [slow turns](Journey.mp4) show introductory help in the square and a single objective at camp. [Bryn’s lesson](FirstSword.jpg) keeps its own prompt. Use the [first-visit check](../smithy.md#first-visit-with-the-controls) to assess whether a new player finds the controls independently. This remains a human check.

## Separate frame times

Each number below is the 95th percentile in milliseconds from one warmed walk. [Raw results](FrameTimes.csv) include peak memory and individual worst frames.

| Segment | Run 1 | Run 2 | Run 3 |
| --- | ---: | ---: | ---: |
| Square | 8.31 | 8.70 | 8.83 |
| Descent | 9.12 | 10.47 | 10.01 |
| Camp | 10.23 | 11.79 | 11.36 |
| Puzzle | 9.88 | 11.15 | 10.56 |
| Climb | 9.73 | 11.01 | 10.35 |

All 15 results stayed within 16.67 ms. The worst camp frame increased from 28.03 to 35.33 ms. All three runs again had two late frames about 11.9 s into camp and one at 22.26 s in the square. The only additional late frame was 16.76 ms at 16.71 s in the first square run. The timing pattern warrants tracking at the pilot review. These runs cannot attribute the spikes to a particular rendering pass.
